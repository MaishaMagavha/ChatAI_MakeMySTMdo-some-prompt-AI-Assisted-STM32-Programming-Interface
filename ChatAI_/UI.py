from PyQt6.QtWidgets import (
    QApplication, QMainWindow, QWidget, QVBoxLayout, QHBoxLayout,
    QListWidget, QPushButton, QTextEdit, QTabWidget, QSplitter,
    QPlainTextEdit, QLineEdit, QStatusBar, QProgressBar,
    QFileDialog, QMessageBox, QFrame, QListWidgetItem, QInputDialog
)
from PyQt6.QtCore import Qt, QSize, QThread, pyqtSignal
from PyQt6.QtGui import QAction, QFont, QColor, QPalette, QLinearGradient
import json
import os
from datetime import datetime
import sys
import subprocess
import traceback

# Add the current directory to Python path to import local modules
current_dir = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, current_dir)

# Import your existing modules with proper error handling
def safe_import():
    """Safely import all required modules with fallbacks"""
    modules = {}
    
    try:
        from prompt_enhancer import enhance_prompt
        modules['enhance_prompt'] = enhance_prompt
        print("Successfully imported prompt_enhancer")
    except ImportError as e:
        print(f"Warning: Could not import prompt_enhancer: {e}")
        def enhance_prompt_fallback(prompt):
            return f"USER REQUEST: {prompt}\n\nEnhanced context would go here.\n\n[/CONFIGURATION_NOTES]"
        modules['enhance_prompt'] = enhance_prompt_fallback
    
    try:
        from sendToAI import query_ai
        modules['query_ai'] = query_ai
        print("Successfully imported sendToAI")
    except ImportError as e:
        print(f"Warning: Could not import sendToAI: {e}")
        def query_ai_fallback(prompt, model="claude-sonnet-4-20250514"):
            code = f"// Example code for: {prompt}\nvoid main() {{\n    // Implementation here\n}}"
            pins = "Example pin configuration would be shown here"
            config = "Example configuration notes would be shown here"
            return code, pins, config
        modules['query_ai'] = query_ai_fallback
    
    try:
        import appendToC
        modules['appendToC'] = appendToC
        print("Successfully imported appendToC")
    except ImportError as e:
        print(f"Warning: Could not import appendToC: {e}")
        class DummyAppendToC:
            @staticmethod
            def append_code(code, filename="main.c"):
                print(f"[Dummy] Would append code to {filename}")
                print(f"Code: {code[:100]}...")
        modules['appendToC'] = DummyAppendToC()
    
    return modules

# Import all modules
modules = safe_import()
enhance_prompt = modules['enhance_prompt']
query_ai = modules['query_ai']
appendToC_module = modules['appendToC']


class AIWorker(QThread):
    """Worker thread for AI processing to keep GUI responsive"""
    
    # Signals for communication with main thread
    enhanced_prompt_ready = pyqtSignal(str)
    ai_response_ready = pyqtSignal(str, str, str)  # code, pin_explanation, config_notes
    error_occurred = pyqtSignal(str)
    build_output_ready = pyqtSignal(str, bool)  # output, success
    status_update = pyqtSignal(str)
    
    def __init__(self, user_prompt, parent=None):
        super().__init__(parent)
        self.user_prompt = user_prompt
        self.fix_attempt = False
        self.original_prompt = user_prompt
        self.build_error = ""
        
    def run(self):
        try:
            if not self.fix_attempt:
                # Normal flow: enhance prompt -> get AI response -> append code -> build
                self.process_normal_flow()
            else:
                # Fix flow: send error to AI -> get fixed code -> append -> build again
                self.process_fix_flow()
                
        except Exception as e:
            error_msg = f"AI Worker Error: {str(e)}\n{traceback.format_exc()}"
            self.error_occurred.emit(error_msg)
    
    def process_normal_flow(self):
        """Process the normal AI workflow"""
        # Step 1: Enhance prompt
        self.status_update.emit("Enhancing prompt with RAG...")
        enhanced_prompt = enhance_prompt(self.user_prompt)
        self.enhanced_prompt_ready.emit(enhanced_prompt)
        
        # Step 2: Send to AI
        self.status_update.emit("Querying AI for code generation...")
        code, pin_explanation, config_notes = query_ai(enhanced_prompt)
        self.ai_response_ready.emit(code, pin_explanation, config_notes)
        
        # Step 3: Append code to file
        self.status_update.emit("Appending code to main.c...")
        try:
            appendToC_module.append_code(code)
            self.status_update.emit("Code appended successfully")
        except Exception as e:
            self.error_occurred.emit(f"Failed to append code: {str(e)}")
            return
        
        # Step 4: Build and flash
        self.status_update.emit("Building and flashing STM32...")
        self.run_build_process()
    
    def process_fix_flow(self):
        """Process the fix workflow when build fails"""
        self.status_update.emit("Sending error to AI for fixing...")
        
        # Create a new prompt with the error
        fix_prompt = f"{self.original_prompt}\n\nBuild Error: {self.build_error}\nPlease fix the code."
        
        # Enhance and send to AI
        enhanced_prompt = enhance_prompt(fix_prompt)
        self.enhanced_prompt_ready.emit(f"FIX ATTEMPT - Enhanced Prompt:\n{enhanced_prompt}")
        
        code, pin_explanation, config_notes = query_ai(enhanced_prompt)
        self.ai_response_ready.emit(code, f"FIXED CODE - {pin_explanation}", f"FIXED CONFIG - {config_notes}")
        
        # Append the fixed code
        self.status_update.emit("Appending fixed code...")
        try:
            appendToC_module.append_code(code)
            self.status_update.emit("Fixed code appended")
        except Exception as e:
            self.error_occurred.emit(f"Failed to append fixed code: {str(e)}")
            return
        
        # Try building again
        self.status_update.emit("Retrying build with fixed code...")
        self.run_build_process()
    
    def run_build_process(self):
        """Run the build process and capture output"""
        try:
            project_path = "/home/magzm/ChatAI/TRY2"
            build_output = ""
            success = True
            
            if os.path.isdir(project_path):
                original_cwd = os.getcwd()
                os.chdir(project_path)
                
                # Run make commands
                commands = ["make", "make flash", "make clean"]
                for cmd in commands:
                    build_output += f"\n=== Running: {cmd} ===\n"
                    try:
                        result = subprocess.run(
                            cmd.split(), 
                            capture_output=True, 
                            text=True,
                            timeout=120  # 2 minute timeout per command
                        )
                        build_output += result.stdout
                        if result.stderr:
                            build_output += f"STDERR: {result.stderr}\n"
                        
                        if result.returncode != 0:
                            success = False
                            build_output += f"Command failed with return code: {result.returncode}\n"
                            break
                            
                    except subprocess.TimeoutExpired:
                        success = False
                        build_output += "Build process timed out after 2 minutes\n"
                        break
                    except Exception as e:
                        success = False
                        build_output += f"Command error: {str(e)}\n"
                        break
                        
                os.chdir(original_cwd)
            else:
                success = False
                build_output += f"Error: Project directory not found: {project_path}\n"
            
            self.build_output_ready.emit(build_output, success)
            
            if not success:
                self.build_error = build_output
                
        except Exception as e:
            self.error_occurred.emit(f"Build process failed: {str(e)}")


class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("STM32 AI Codeflow")
        self.resize(1200, 700)
        
        # Initialize data storage
        self.chat_data = {}  # {chat_name: {'messages': str, 'code': str, 'build_log': str}}
        self.projects_file = "stm32_projects.json"
        
        # AI worker thread
        self.ai_worker = None
        
        # Load saved projects before setting up UI
        self.load_projects()
        
        self.setup_ui()
        self.apply_styles()

    def load_projects(self):
        """Load projects from JSON file when application starts"""
        try:
            if os.path.exists(self.projects_file):
                with open(self.projects_file, 'r') as f:
                    data = json.load(f)
                    self.chat_data = data.get('chat_data', {})
                    
                    # If no projects exist, create a default one
                    if not self.chat_data:
                        self.chat_data["Chat 1"] = {
                            'messages': '', 
                            'code': '', 
                            'build_log': '',
                            'created': datetime.now().isoformat(),
                            'last_modified': datetime.now().isoformat()
                        }
            else:
                # Create default project if no save file exists
                self.chat_data["Chat 1"] = {
                    'messages': '', 
                    'code': '', 
                    'build_log': '',
                    'created': datetime.now().isoformat(),
                    'last_modified': datetime.now().isoformat()
                }
        except Exception as e:
            print(f"Error loading projects: {e}")
            # Fallback: create default project
            self.chat_data["Chat 1"] = {
                'messages': '', 
                'code': '', 
                'build_log': '',
                'created': datetime.now().isoformat(),
                'last_modified': datetime.now().isoformat()
            }

    def save_projects(self):
        """Save all projects to JSON file"""
        try:
            # Update last modified for current project before saving
            current_item = self.project_list.currentItem()
            if current_item:
                chat_name = current_item.text()
                if chat_name in self.chat_data:
                    self.chat_data[chat_name]['last_modified'] = datetime.now().isoformat()
            
            data = {
                'chat_data': self.chat_data,
                'metadata': {
                    'last_saved': datetime.now().isoformat(),
                    'total_projects': len(self.chat_data)
                }
            }
            
            with open(self.projects_file, 'w') as f:
                json.dump(data, f, indent=2)
                
        except Exception as e:
            print(f"Error saving projects: {e}")
            QMessageBox.warning(self, "Save Error", f"Could not save projects: {e}")

    def closeEvent(self, event):
        """Override close event to save projects before closing"""
        self.save_current_chat()
        self.save_projects()
        
        # Stop any running AI worker
        if self.ai_worker and self.ai_worker.isRunning():
            self.ai_worker.terminate()
            self.ai_worker.wait()
        
        # Optional: Ask for confirmation
        reply = QMessageBox.question(
            self, 
            "Exit Confirmation",
            "Are you sure you want to exit? All projects will be saved automatically.",
            QMessageBox.StandardButton.Yes | QMessageBox.StandardButton.No,
            QMessageBox.StandardButton.No
        )
        
        if reply == QMessageBox.StandardButton.Yes:
            event.accept()
        else:
            event.ignore()

    def setup_ui(self):
        # ===== Toolbar =====
        new_project_action = QAction("New Project", self)
        rename_project_action = QAction("Rename", self)
        delete_project_action = QAction("Delete", self)
        save_projects_action = QAction("Save All", self)
        export_project_action = QAction("Export", self)
        import_project_action = QAction("Import", self)
        
        new_project_action.triggered.connect(self.create_new_project)
        rename_project_action.triggered.connect(self.rename_project)
        delete_project_action.triggered.connect(self.delete_project)
        save_projects_action.triggered.connect(self.save_projects)
        export_project_action.triggered.connect(self.export_project)
        import_project_action.triggered.connect(self.import_project)

        toolbar = self.addToolBar("Main")
        toolbar.addAction(new_project_action)
        toolbar.addAction(rename_project_action)
        toolbar.addAction(delete_project_action)
        toolbar.addSeparator()
        toolbar.addAction(save_projects_action)
        toolbar.addAction(export_project_action)
        toolbar.addAction(import_project_action)

        # ===== Status Bar =====
        self.status_bar = QStatusBar()
        self.progress = QProgressBar()
        self.progress.setMaximumWidth(200)
        self.status_bar.addPermanentWidget(self.progress)
        self.setStatusBar(self.status_bar)

        # ===== Sidebar (Project List) =====
        self.project_list = QListWidget()
        
        # Populate project list from loaded data
        for project_name in self.chat_data.keys():
            self.project_list.addItem(project_name)
        
        # If no projects were loaded, create default
        if self.project_list.count() == 0:
            self.project_list.addItem("Chat 1")
            self.chat_data["Chat 1"] = {
                'messages': '', 
                'code': '', 
                'build_log': '',
                'created': datetime.now().isoformat(),
                'last_modified': datetime.now().isoformat()
            }
        
        self.project_list.currentItemChanged.connect(self.switch_project)
        self.project_list.setCurrentRow(0)

        sidebar_layout = QVBoxLayout()
        sidebar_layout.addWidget(self.project_list)
        
        # Add project info panel
        self.project_info = QTextEdit()
        self.project_info.setMaximumHeight(150)
        self.project_info.setReadOnly(True)
        sidebar_layout.addWidget(self.project_info)
        
        sidebar_widget = QWidget()
        sidebar_widget.setLayout(sidebar_layout)

        # ===== Main Tabs =====
        self.tab_widget = QTabWidget()

        # --- Chat Tab ---
        chat_tab = QWidget()
        chat_tab.setLayout(self._build_chat_tab())
        self.tab_widget.addTab(chat_tab, "Chat")

        # --- Code Tab ---
        self.code_editor = QPlainTextEdit()
        self.code_editor.setReadOnly(False)  # Allow editing code
        self.code_editor.setFont(QFont("Courier New", 10))
        self.code_editor.textChanged.connect(self.on_code_changed)
        code_tab = QWidget()
        code_layout = QVBoxLayout()
        code_layout.addWidget(self.code_editor)
        code_tab.setLayout(code_layout)
        self.tab_widget.addTab(code_tab, "Code")

        # --- Build Log Tab ---
        self.build_log = QPlainTextEdit()
        self.build_log.setReadOnly(True)
        self.build_log.setFont(QFont("Courier New", 10))
        build_tab = QWidget()
        build_layout = QVBoxLayout()
        build_layout.addWidget(self.build_log)
        build_tab.setLayout(build_layout)
        self.tab_widget.addTab(build_tab, "Build Log")

        # ===== Splitter (Sidebar + Main Area) =====
        splitter = QSplitter()
        splitter.addWidget(sidebar_widget)
        splitter.addWidget(self.tab_widget)
        splitter.setStretchFactor(1, 4)
        self.setCentralWidget(splitter)
        
        # Load the first project
        self.switch_project(self.project_list.currentItem(), None)

    def apply_styles(self):
        """Apply the color scheme to the entire application"""
        self.setStyleSheet("""
            QMainWindow {
                background-color: #2b2b2b;
                color: #e0e0e0;
            }
            
            /* Toolbar Styles */
            QToolBar {
                background-color: #3c3c3c;
                border: none;
                padding: 5px;
                spacing: 10px;
            }
            
            QToolBar QToolButton {
                background-color: #505050;
                color: #e0e0e0;
                border: 1px solid #606060;
                border-radius: 4px;
                padding: 6px 12px;
                font-weight: bold;
            }
            
            QToolBar QToolButton:hover {
                background-color: #606060;
                border: 1px solid #707070;
            }
            
            QToolBar QToolButton:pressed {
                background-color: #404040;
            }
            
            /* Sidebar Styles */
            QListWidget {
                background-color: #3c3c3c;
                border: 1px solid #404040;
                border-radius: 6px;
                outline: none;
                font-size: 14px;
            }
            
            QListWidget::item {
                background-color: #3c3c3c;
                color: #b0b0b0;
                border: none;
                padding: 10px;
                border-radius: 4px;
            }
            
            QListWidget::item:selected {
                background-color: #0078d7;
                color: white;
                border: none;
            }
            
            QListWidget::item:hover {
                background-color: #505050;
            }
            
            /* Tab Widget Styles */
            QTabWidget::pane {
                border: 1px solid #404040;
                background-color: #2b2b2b;
                border-radius: 6px;
            }
            
            QTabBar::tab {
                background-color: #3c3c3c;
                color: #b0b0b0;
                padding: 8px 16px;
                margin-right: 2px;
                border-top-left-radius: 4px;
                border-top-right-radius: 4px;
                font-weight: bold;
            }
            
            QTabBar::tab:selected {
                background-color: #0078d7;
                color: white;
            }
            
            QTabBar::tab:hover:!selected {
                background-color: #505050;
            }
            
            /* Status Bar */
            QStatusBar {
                background-color: #3c3c3c;
                color: #b0b0b0;
                border-top: 1px solid #404040;
            }
            
            QProgressBar {
                border: 1px solid #404040;
                border-radius: 4px;
                text-align: center;
                background-color: #2b2b2b;
            }
            
            QProgressBar::chunk {
                background-color: #0078d7;
                border-radius: 3px;
            }
            
            /* Splitter */
            QSplitter::handle {
                background-color: #404040;
                width: 4px;
            }
            
            QSplitter::handle:hover {
                background-color: #505050;
            }
            
            /* Project Info Panel */
            QTextEdit#project_info {
                background-color: #2d2d2d;
                border: 1px solid #404040;
                border-radius: 6px;
                padding: 8px;
                font-size: 12px;
                color: #a0a0a0;
            }
        """)
        self.project_info.setObjectName("project_info")

    def _build_chat_tab(self):
        layout = QVBoxLayout()
        layout.setContentsMargins(10, 10, 10, 10)
        layout.setSpacing(10)
        
        # Chat Area
        self.chat_area = QTextEdit()
        self.chat_area.setReadOnly(True)
        self.chat_area.setStyleSheet("""
            QTextEdit {
                background-color: #1e1e1e;
                color: #e0e0e0;
                border-radius: 8px;
                padding: 15px;
                border: 1px solid #404040;
                font-size: 14px;
                line-height: 1.4;
            }
        """)

        # Input Area
        input_frame = QFrame()
        input_frame.setFrameShape(QFrame.Shape.StyledPanel)
        input_frame.setStyleSheet("""
            QFrame {
                background-color: #3c3c3c;
                border-radius: 8px;
                padding: 8px;
            }
        """)
        
        input_layout = QHBoxLayout(input_frame)
        input_layout.setContentsMargins(5, 5, 5, 5)

        self.prompt_input = QLineEdit()
        self.prompt_input.setPlaceholderText("Type a command, e.g. 'Blink LED on PB5'...")
        self.prompt_input.setMinimumHeight(40)
        self.prompt_input.returnPressed.connect(self.send_prompt)
        self.prompt_input.setStyleSheet("""
            QLineEdit {
                background-color: #2b2b2b;
                color: #e0e0e0;
                border: 2px solid #505050;
                border-radius: 6px;
                padding: 8px 12px;
                font-size: 14px;
                selection-background-color: #0078d7;
            }
            QLineEdit:focus {
                border: 2px solid #0078d7;
            }
            QLineEdit::placeholder {
                color: #808080;
                font-style: italic;
            }
        """)

        self.send_button = QPushButton("Send")
        self.send_button.setMinimumWidth(100)
        self.send_button.setMinimumHeight(40)
        self.send_button.setStyleSheet("""
            QPushButton {
                background-color: #0078d7;
                color: white;
                font-weight: bold;
                border-radius: 6px;
                border: none;
                font-size: 14px;
            }
            QPushButton:hover {
                background-color: #1084e3;
            }
            QPushButton:pressed {
                background-color: #006cc0;
            }
            QPushButton:disabled {
                background-color: #505050;
                color: #808080;
            }
        """)
        self.send_button.clicked.connect(self.send_prompt)

        input_layout.addWidget(self.prompt_input)
        input_layout.addWidget(self.send_button)

        layout.addWidget(self.chat_area, 4)
        layout.addWidget(input_frame, 1)
        
        return layout

    def update_project_info(self, project_name):
        """Update the project information panel"""
        if project_name in self.chat_data:
            data = self.chat_data[project_name]
            created = data.get('created', 'Unknown')
            modified = data.get('last_modified', 'Unknown')
            
            # Format dates nicely
            try:
                created_dt = datetime.fromisoformat(created)
                modified_dt = datetime.fromisoformat(modified)
                created_str = created_dt.strftime("%Y-%m-%d %H:%M")
                modified_str = modified_dt.strftime("%Y-%m-%d %H:%M")
            except:
                created_str = created
                modified_str = modified
            
            info_html = f"""
            <div style='color: #e0e0e0;'>
                <h4 style='color: #0078d7; margin: 0;'>{project_name}</h4>
                <p style='margin: 5px 0;'><b>Created:</b> {created_str}</p>
                <p style='margin: 5px 0;'><b>Modified:</b> {modified_str}</p>
                <p style='margin: 5px 0;'><b>Messages:</b> {len(data.get('messages', ''))} chars</p>
                <p style='margin: 5px 0;'><b>Code:</b> {len(data.get('code', ''))} chars</p>
            </div>
            """
            self.project_info.setHtml(info_html)

    # ===== Project Management =====
    def create_new_project(self):
        # Save current chat data before switching
        self.save_current_chat()
        
        count = self.project_list.count() + 1
        new_name = f"Chat {count}"
        
        # Initialize empty data for new chat with timestamps
        self.chat_data[new_name] = {
            'messages': '', 
            'code': '', 
            'build_log': '',
            'created': datetime.now().isoformat(),
            'last_modified': datetime.now().isoformat()
        }
        
        # Add to list and switch
        self.project_list.addItem(new_name)
        self.project_list.setCurrentRow(self.project_list.count() - 1)
        
        # Auto-save after creating new project
        self.save_projects()

    def rename_project(self):
        current = self.project_list.currentItem()
        if not current:
            QMessageBox.warning(self, "Rename Project", "No project selected.")
            return
        
        old_name = current.text()
        new_name, ok = QInputDialog.getText(self, "Rename Project", "New project name:", text=old_name)
        
        if ok and new_name and new_name != old_name:
            # Update the data storage
            if old_name in self.chat_data:
                self.chat_data[new_name] = self.chat_data.pop(old_name)
                self.chat_data[new_name]['last_modified'] = datetime.now().isoformat()
            
            # Update the list item
            current.setText(new_name)
            
            # Auto-save after rename
            self.save_projects()

    def delete_project(self):
        current_row = self.project_list.currentRow()
        if current_row >= 0:
            current_item = self.project_list.currentItem()
            chat_name = current_item.text()
            
            # Confirm deletion
            reply = QMessageBox.question(
                self, 
                "Delete Project", 
                f"Are you sure you want to delete '{chat_name}'?",
                QMessageBox.StandardButton.Yes | QMessageBox.StandardButton.No,
                QMessageBox.StandardButton.No
            )
            
            if reply == QMessageBox.StandardButton.Yes:
                # Remove chat data
                if chat_name in self.chat_data:
                    del self.chat_data[chat_name]
                
                # Disconnect the signal temporarily to prevent switch_project from being called
                self.project_list.currentItemChanged.disconnect(self.switch_project)
                
                self.project_list.takeItem(current_row)
                
                # Reconnect the signal
                self.project_list.currentItemChanged.connect(self.switch_project)
                
                # Clear display if no chats remain
                if self.project_list.count() == 0:
                    self.chat_area.clear()
                    self.code_editor.clear()
                    self.build_log.clear()
                    self.project_info.clear()
                    self.status_bar.showMessage("No active project")
                else:
                    # Switch to another project
                    self.project_list.setCurrentRow(0)
                
                # Auto-save after deletion
                self.save_projects()

    def export_project(self):
        """Export current project to a file"""
        current_item = self.project_list.currentItem()
        if not current_item:
            QMessageBox.warning(self, "Export", "No project selected.")
            return
            
        project_name = current_item.text()
        filename, _ = QFileDialog.getSaveFileName(
            self, 
            "Export Project", 
            f"{project_name}.json", 
            "JSON Files (*.json)"
        )
        
        if filename:
            try:
                data = {
                    'project_name': project_name,
                    'chat_data': self.chat_data.get(project_name, {}),
                    'exported': datetime.now().isoformat()
                }
                
                with open(filename, 'w') as f:
                    json.dump(data, f, indent=2)
                    
                QMessageBox.information(self, "Export Successful", f"Project '{project_name}' exported successfully!")
            except Exception as e:
                QMessageBox.critical(self, "Export Error", f"Could not export project: {e}")

    def import_project(self):
        """Import a project from file"""
        filename, _ = QFileDialog.getOpenFileName(
            self, 
            "Import Project", 
            "", 
            "JSON Files (*.json)"
        )
        
        if filename:
            try:
                with open(filename, 'r') as f:
                    data = json.load(f)
                
                project_name = data.get('project_name', 'Imported Project')
                chat_data = data.get('chat_data', {})
                
                # Ensure unique name
                base_name = project_name
                counter = 1
                while project_name in self.chat_data:
                    project_name = f"{base_name} ({counter})"
                    counter += 1
                
                # Add imported project
                self.chat_data[project_name] = chat_data
                self.chat_data[project_name]['last_modified'] = datetime.now().isoformat()
                
                # Add to list and switch
                self.project_list.addItem(project_name)
                self.project_list.setCurrentRow(self.project_list.count() - 1)
                
                # Auto-save after import
                self.save_projects()
                
                QMessageBox.information(self, "Import Successful", f"Project '{project_name}' imported successfully!")
            except Exception as e:
                QMessageBox.critical(self, "Import Error", f"Could not import project: {e}")

    def switch_project(self, current, previous):
        # Save previous chat data before switching away
        if previous and hasattr(self, 'chat_area'):
            prev_name = previous.text()
            # Only save if the project still exists (hasn't been deleted)
            if prev_name in self.chat_data:
                # Get the creation date from existing data or use current time
                created_date = self.chat_data[prev_name].get('created', datetime.now().isoformat())
                
                self.chat_data[prev_name] = {
                    'messages': self.chat_area.toHtml(),
                    'code': self.code_editor.toPlainText(),
                    'build_log': self.build_log.toPlainText(),
                    'created': created_date,
                    'last_modified': datetime.now().isoformat()
                }
        
        # Load new chat data
        if current and hasattr(self, 'chat_area'):
            chat_name = current.text()
            self.status_bar.showMessage(f"Active Project: {chat_name}")
            
            # Load chat data or initialize if doesn't exist
            if chat_name not in self.chat_data:
                self.chat_data[chat_name] = {
                    'messages': '', 
                    'code': '', 
                    'build_log': '',
                    'created': datetime.now().isoformat(),
                    'last_modified': datetime.now().isoformat()
                }
            
            # Load the saved data for this chat
            data = self.chat_data[chat_name]
            self.chat_area.setHtml(data.get('messages', ''))
            self.code_editor.setPlainText(data.get('code', ''))
            self.build_log.setPlainText(data.get('build_log', ''))
            
            # Update project info panel
            self.update_project_info(chat_name)
    
    def save_current_chat(self):
        """Save the current chat's data"""
        current_item = self.project_list.currentItem()
        if current_item:
            chat_name = current_item.text()
            # Only save if the project exists
            if chat_name in self.chat_data:
                # Get the creation date from existing data or use current time
                created_date = self.chat_data[chat_name].get('created', datetime.now().isoformat())
                
                self.chat_data[chat_name] = {
                    'messages': self.chat_area.toHtml(),
                    'code': self.code_editor.toPlainText(),
                    'build_log': self.build_log.toPlainText(),
                    'created': created_date,
                    'last_modified': datetime.now().isoformat()
                }

    def on_code_changed(self):
        """Auto-save when code is modified"""
        self.save_current_chat()

    # ===== AI Chatbot Functionality =====
    def send_prompt(self):
        """Main chatbot workflow entry point"""
        prompt = self.prompt_input.text().strip()
        if not prompt:
            return

        # Don't allow multiple concurrent AI requests
        if self.ai_worker and self.ai_worker.isRunning():
            QMessageBox.warning(self, "AI Busy", "Please wait for the current AI request to complete.")
            return

        # Display user message
        self.chat_area.append(f"""
        <div style='background-color: #2d2d2d; padding: 12px; border-radius: 8px; margin: 8px 0; border-left: 4px solid #0078d7;'>
            <span style='color: #0078d7; font-weight: bold;'>You:</span>
            <span style='color: #e0e0e0;'>{prompt}</span>
        </div>
        """)
        
        self.prompt_input.clear()
        self.send_button.setEnabled(False)
        self.status_bar.showMessage("Processing your request...")

        # Start AI worker thread
        self.ai_worker = AIWorker(prompt)
        self.ai_worker.enhanced_prompt_ready.connect(self.on_enhanced_prompt_ready)
        self.ai_worker.ai_response_ready.connect(self.on_ai_response_ready)
        self.ai_worker.build_output_ready.connect(self.on_build_output_ready)
        self.ai_worker.error_occurred.connect(self.on_ai_error)
        self.ai_worker.status_update.connect(self.status_bar.showMessage)
        self.ai_worker.start()

    def on_enhanced_prompt_ready(self, enhanced_prompt):
        """Display the enhanced prompt in chat"""
        self.chat_area.append(f"""
        <div style='background-color: #1e3a5f; padding: 12px; border-radius: 8px; margin: 8px 0; border-left: 4px solid #FFA500;'>
            <span style='color: #FFA500; font-weight: bold;'>Enhanced Prompt:</span>
            <pre style='color: #e0e0e0; white-space: pre-wrap;'>{enhanced_prompt}</pre>
        </div>
        """)
        self.save_current_chat()

    def on_ai_response_ready(self, code, pin_explanation, config_notes):
        """Display AI response and update code editor"""
        # Display pin explanation and config notes in chat
        self.chat_area.append(f"""
        <div style='background-color: #1e3a5f; padding: 12px; border-radius: 8px; margin: 8px 0; border-left: 4px solid #4CAF50;'>
            <span style='color: #4CAF50; font-weight: bold;'>AI Assistant:</span>
            <div style='color: #e0e0e0; margin-bottom: 10px;'><b>Pin Configuration:</b><br/>{pin_explanation}</div>
            <div style='color: #e0e0e0;'><b>Configuration Notes:</b><br/>{config_notes}</div>
        </div>
        """)
        
        # Update code editor
        self.code_editor.setPlainText(code)
        
        # Switch to code tab to show the generated code
        self.tab_widget.setCurrentIndex(1)  # Code tab
        
        self.save_current_chat()

    def on_build_output_ready(self, build_output, success):
        """Handle build completion"""
        # Update build log
        self.build_log.setPlainText(build_output)
        
        # Display build result in chat
        if success:
            self.chat_area.append(f"""
            <div style='background-color: #1e5f3a; padding: 12px; border-radius: 8px; margin: 8px 0; border-left: 4px solid #4CAF50;'>
                <span style='color: #4CAF50; font-weight: bold;'>Build System:</span>
                <span style='color: #e0e0e0;'>✅ Build and flash successful!</span>
            </div>
            """)
            self.status_bar.showMessage("Build successful!")
        else:
            self.chat_area.append(f"""
            <div style='background-color: #5f1e1e; padding: 12px; border-radius: 8px; margin: 8px 0; border-left: 4px solid #ff4444;'>
                <span style='color: #ff4444; font-weight: bold;'>Build System:</span>
                <span style='color: #e0e0e0;'>❌ Build failed! Attempting auto-fix...</span>
            </div>
            """)
            
            # Start fix attempt
            self.ai_worker.fix_attempt = True
            self.ai_worker.start()
            return
        
        # Switch to build log tab to show results
        self.tab_widget.setCurrentIndex(2)  # Build Log tab
        
        self.send_button.setEnabled(True)
        self.save_current_chat()

    def on_ai_error(self, error_message):
        """Handle AI worker errors"""
        self.chat_area.append(f"""
        <div style='background-color: #5f1e1e; padding: 12px; border-radius: 8px; margin: 8px 0; border-left: 4px solid #ff4444;'>
            <span style='color: #ff4444; font-weight: bold;'>Error:</span>
            <pre style='color: #e0e0e0; white-space: pre-wrap;'>{error_message}</pre>
        </div>
        """)
        
        self.send_button.setEnabled(True)
        self.status_bar.showMessage("Error occurred")
        self.save_current_chat()


if __name__ == "__main__":
    app = QApplication([])
    
    # Set a dark theme for the entire application
    app.setStyle("Fusion")
    
    window = MainWindow()
    window.show()
    app.exec()