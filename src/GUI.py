#!/usr/bin/env python3
# Maisha Magavha 20 August 2025
# University of Cape Town
# GUI.py - Enhanced STM32 AI Assistant with automated workflow
import os, sys, json, traceback
from datetime import datetime

from PyQt6.QtCore import Qt, QObject, pyqtSignal as Signal, pyqtSlot as Slot, QRunnable, QThreadPool, QTimer
from PyQt6.QtGui import QFont, QPalette, QColor, QPixmap, QPainter, QLinearGradient
from PyQt6.QtWidgets import (
    QApplication, QMainWindow, QWidget, QVBoxLayout, QHBoxLayout,
    QPlainTextEdit, QTextEdit, QPushButton, QLabel, QSplitter,
    QTabWidget, QFileDialog, QProgressBar, QStatusBar, QMessageBox,
    QFrame, QScrollArea, QSizePolicy
)

from prompt_enhancer import enhance_prompt, DEFAULTS
from ai_interface import AIClient, AIError
from project_manager import ProjectManager
from build_system import BuildRunner
from hardware_manager import HardwareFlasher
from error_parser import parse_gcc_errors
from c_highlighter import CSyntaxHighlighter


# ---------- Enhanced Worker with detailed progress reporting ----------
class WorkerSignals(QObject):
    progress = Signal(str)         # Step description
    sub_progress = Signal(str)     # Detailed status within step
    result = Signal(object)        # Return value
    error = Signal(str)            # Error text
    finished = Signal()
    step_complete = Signal(str)    # Step completion notification

class AutomatedWorker(QRunnable):
    def __init__(self, main_window, prompt):
        super().__init__()
        self.main_window = main_window
        self.prompt = prompt
        self.signals = WorkerSignals()

    @Slot()
    def run(self):
        try:
            # Step 1: Enhance prompt
            self.signals.progress.emit("🔧 Enhancing Prompt")
            self.signals.sub_progress.emit("Analyzing user input and adding technical details...")
            enhanced = enhance_prompt(self.prompt, DEFAULTS)
            self.signals.step_complete.emit(f"✅ Enhanced prompt: {enhanced[:100]}...")
            
            # Step 2: Generate code
            self.signals.progress.emit("🤖 Generating Code")
            self.signals.sub_progress.emit("Sending request to AI model...")
            ai_result = self.main_window.ai.generate_code(enhanced, self.main_window.project["history"])
            code = ai_result.get("code", "")
            self.signals.step_complete.emit(f"✅ Generated {len(code.splitlines())} lines of C code")
            
            # Step 3: Save and compile
            self.signals.progress.emit("⚙️ Compiling Code")
            self.signals.sub_progress.emit("Saving source files and running GCC...")
            self.main_window.pm.save_code(self.main_window.project, code)
            
            # Build in main thread (simplified for this example)
            self.signals.result.emit({
                'enhanced': enhanced,
                'ai_result': ai_result,
                'code': code
            })
            
        except Exception as e:
            tb = traceback.format_exc()
            self.signals.error.emit(f"❌ Error: {e}\n{tb}")
        finally:
            self.signals.finished.emit()


# -------------------- Custom Styled Widgets --------------------
class ModernButton(QPushButton):
    def __init__(self, text, primary=False):
        super().__init__(text)
        self.setMinimumHeight(45)
        self.setFont(QFont("Arial", 11, QFont.Weight.Bold))
        if primary:
            self.setStyleSheet("""
                QPushButton {
                    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                        stop:0 #4CAF50, stop:1 #45a049);
                    color: white;
                    border: none;
                    border-radius: 8px;
                    padding: 8px 16px;
                }
                QPushButton:hover {
                    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                        stop:0 #5CBF60, stop:1 #4CAF50);
                }
                QPushButton:pressed {
                    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                        stop:0 #45a049, stop:1 #3d8b40);
                }
                QPushButton:disabled {
                    background: #cccccc;
                    color: #666666;
                }
            """)
        else:
            self.setStyleSheet("""
                QPushButton {
                    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                        stop:0 #f0f0f0, stop:1 #e0e0e0);
                    color: #333333;
                    border: 1px solid #cccccc;
                    border-radius: 8px;
                    padding: 8px 16px;
                }
                QPushButton:hover {
                    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                        stop:0 #ffffff, stop:1 #f0f0f0);
                    border: 1px solid #999999;
                }
                QPushButton:pressed {
                    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                        stop:0 #e0e0e0, stop:1 #d0d0d0);
                }
            """)

class StepIndicator(QFrame):
    def __init__(self):
        super().__init__()
        self.setFrameStyle(QFrame.Shape.StyledPanel)
        self.setStyleSheet("""
            QFrame {
                background-color: #f8f9fa;
                border: 1px solid #e0e0e0;
                border-radius: 10px;
                padding: 10px;
            }
        """)
        self.layout = QVBoxLayout(self)
        self.current_step = QLabel("Ready to process your request")
        self.current_step.setFont(QFont("Arial", 12, QFont.Weight.Bold))
        self.current_step.setStyleSheet("color: #2196F3; margin: 5px 0;")
        
        self.sub_step = QLabel("Enter a prompt and click 'Send Prompt' to begin")
        self.sub_step.setFont(QFont("Arial", 10))
        self.sub_step.setStyleSheet("color: #666666; margin: 2px 0;")
        self.sub_step.setWordWrap(True)
        
        self.layout.addWidget(self.current_step)
        self.layout.addWidget(self.sub_step)
        self.layout.setContentsMargins(15, 10, 15, 10)

    def update_step(self, step_text):
        self.current_step.setText(step_text)

    def update_substep(self, substep_text):
        self.sub_step.setText(substep_text)

class ChatMessage(QFrame):
    def __init__(self, role, content, timestamp=None):
        super().__init__()
        self.setFrameStyle(QFrame.Shape.StyledPanel)
        
        if role == "user":
            self.setStyleSheet("""
                QFrame {
                    background-color: #e3f2fd;
                    border: 1px solid #bbdefb;
                    border-radius: 12px;
                    margin: 5px 20px 5px 80px;
                    padding: 10px;
                }
            """)
        elif role == "assistant":
            self.setStyleSheet("""
                QFrame {
                    background-color: #f1f8e9;
                    border: 1px solid #c8e6c9;
                    border-radius: 12px;
                    margin: 5px 80px 5px 20px;
                    padding: 10px;
                }
            """)
        else:  # system
            self.setStyleSheet("""
                QFrame {
                    background-color: #fff3e0;
                    border: 1px solid #ffcc02;
                    border-radius: 12px;
                    margin: 5px 40px;
                    padding: 8px;
                }
            """)
        
        layout = QVBoxLayout(self)
        
        # Header with role and timestamp
        header = QHBoxLayout()
        role_label = QLabel(role.title())
        role_label.setFont(QFont("Arial", 9, QFont.Weight.Bold))
        role_label.setStyleSheet("color: #555555;")
        
        if timestamp is None:
            timestamp = datetime.now().strftime("%H:%M:%S")
        time_label = QLabel(timestamp)
        time_label.setFont(QFont("Arial", 8))
        time_label.setStyleSheet("color: #888888;")
        
        header.addWidget(role_label)
        header.addStretch()
        header.addWidget(time_label)
        
        # Content
        content_label = QLabel(content)
        content_label.setWordWrap(True)
        content_label.setFont(QFont("Arial", 10))
        content_label.setStyleSheet("color: #333333; margin: 5px 0;")
        
        layout.addLayout(header)
        layout.addWidget(content_label)
        layout.setContentsMargins(12, 8, 12, 8)


# --------------------------------- MainWindow --------------------------------
class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("🔧 STM32 AI Assistant - Intelligent Embedded Development")
        self.resize(1400, 900)
        
        # Apply modern dark theme
        self.setStyleSheet("""
            QMainWindow {
                background-color: #fafafa;
            }
            QTabWidget::pane {
                border: 1px solid #cccccc;
                border-radius: 8px;
                background-color: white;
            }
            QTabBar::tab {
                background-color: #e0e0e0;
                padding: 8px 16px;
                margin-right: 2px;
                border-top-left-radius: 8px;
                border-top-right-radius: 8px;
            }
            QTabBar::tab:selected {
                background-color: white;
                border-bottom: 2px solid #2196F3;
            }
            QPlainTextEdit {
                border: 1px solid #e0e0e0;
                border-radius: 6px;
                background-color: white;
                font-family: 'Consolas', 'Monaco', monospace;
                padding: 8px;
            }
            QTextEdit {
                border: 1px solid #e0e0e0;
                border-radius: 6px;
                background-color: white;
                padding: 8px;
            }
        """)

        self.threadpool = QThreadPool.globalInstance()
        self.project = None
        self.ai = AIClient()
        self.is_processing = False

        # Initialize managers
        self.pm = ProjectManager()
        self.builder = None
        self.flasher = None

        self.setup_ui()
        self.setup_connections()
        
        # Create project after UI is set up
        self.create_new_project()

    def setup_ui(self):
        central = QWidget()
        self.setCentralWidget(central)
        main_layout = QVBoxLayout(central)
        main_layout.setSpacing(15)
        main_layout.setContentsMargins(20, 20, 20, 20)

        # Header section
        header = self.create_header()
        main_layout.addWidget(header)

        # Step indicator
        self.step_indicator = StepIndicator()
        main_layout.addWidget(self.step_indicator)

        # Main content area
        content_splitter = QSplitter(Qt.Orientation.Horizontal)
        
        # Left panel - Chat interface
        left_panel = self.create_chat_panel()
        content_splitter.addWidget(left_panel)
        
        # Right panel - Code and logs
        right_panel = self.create_code_panel()
        content_splitter.addWidget(right_panel)
        
        content_splitter.setStretchFactor(0, 1)
        content_splitter.setStretchFactor(1, 2)
        main_layout.addWidget(content_splitter, 1)

        # Status bar
        self.setup_status_bar()

    def create_header(self):
        header_frame = QFrame()
        header_frame.setStyleSheet("""
            QFrame {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                    stop:0 #1976d2, stop:1 #2196f3);
                border-radius: 12px;
                padding: 15px;
            }
        """)
        
        layout = QHBoxLayout(header_frame)
        
        # Title and description
        title_layout = QVBoxLayout()
        title = QLabel("🚀 STM32 AI Assistant")
        title.setFont(QFont("Arial", 18, QFont.Weight.Bold))
        title.setStyleSheet("color: white;")
        
        subtitle = QLabel("Transform natural language into embedded C code automatically")
        subtitle.setFont(QFont("Arial", 11))
        subtitle.setStyleSheet("color: rgba(255, 255, 255, 0.8);")
        
        title_layout.addWidget(title)
        title_layout.addWidget(subtitle)
        layout.addLayout(title_layout, 1)
        
        # Project management buttons
        btn_layout = QHBoxLayout()
        self.btn_new = ModernButton("New Project")
        self.btn_save = ModernButton("Save Project")
        self.btn_load = ModernButton("Load Project")
        
        for btn in [self.btn_new, self.btn_save, self.btn_load]:
            btn.setMaximumWidth(120)
            btn_layout.addWidget(btn)
        
        layout.addLayout(btn_layout)
        return header_frame

    def create_chat_panel(self):
        panel = QFrame()
        panel.setStyleSheet("""
            QFrame {
                background-color: white;
                border: 1px solid #e0e0e0;
                border-radius: 12px;
            }
        """)
        
        layout = QVBoxLayout(panel)
        layout.setContentsMargins(15, 15, 15, 15)
        
        # Chat title
        chat_title = QLabel("💬 Conversation")
        chat_title.setFont(QFont("Arial", 14, QFont.Weight.Bold))
        chat_title.setStyleSheet("color: #333333; margin-bottom: 10px;")
        layout.addWidget(chat_title)
        
        # Chat history (scrollable)
        self.chat_scroll = QScrollArea()
        self.chat_widget = QWidget()
        self.chat_layout = QVBoxLayout(self.chat_widget)
        self.chat_layout.addStretch()  # Push messages to top
        
        self.chat_scroll.setWidget(self.chat_widget)
        self.chat_scroll.setWidgetResizable(True)
        self.chat_scroll.setStyleSheet("""
            QScrollArea {
                border: 1px solid #f0f0f0;
                border-radius: 8px;
                background-color: #fafafa;
            }
        """)
        layout.addWidget(self.chat_scroll, 1)
        
        # Input area
        input_frame = QFrame()
        input_frame.setStyleSheet("""
            QFrame {
                background-color: #f8f9fa;
                border: 1px solid #e0e0e0;
                border-radius: 10px;
                padding: 10px;
            }
        """)
        input_layout = QVBoxLayout(input_frame)
        
        input_label = QLabel("✍️ Describe what you want your STM32 to do:")
        input_label.setFont(QFont("Arial", 10, QFont.Weight.Bold))
        input_label.setStyleSheet("color: #555555; margin-bottom: 5px;")
        input_layout.addWidget(input_label)
        
        self.prompt_edit = QTextEdit()
        self.prompt_edit.setPlaceholderText(
            "Example: 'Blink an LED connected to pin PA5 every 500ms using Timer2' or "
            "'Read temperature from DHT22 sensor on pin PB3 and display on UART'"
        )
        self.prompt_edit.setMaximumHeight(100)
        self.prompt_edit.setFont(QFont("Arial", 11))
        input_layout.addWidget(self.prompt_edit)
        
        # Send button
        btn_layout = QHBoxLayout()
        btn_layout.addStretch()
        self.btn_send = ModernButton("🚀 Send Prompt", primary=True)
        self.btn_send.setMinimumWidth(150)
        btn_layout.addWidget(self.btn_send)
        
        input_layout.addLayout(btn_layout)
        layout.addWidget(input_frame)
        
        return panel

    def create_code_panel(self):
        tabs = QTabWidget()
        
        # Code tab
        code_tab = QWidget()
        code_layout = QVBoxLayout(code_tab)
        
        code_header = QHBoxLayout()
        code_title = QLabel("📝 Generated C Code")
        code_title.setFont(QFont("Arial", 12, QFont.Weight.Bold))
        code_header.addWidget(code_title)
        code_header.addStretch()
        
        self.btn_manual_compile = ModernButton("🔨 Compile")
        self.btn_manual_flash = ModernButton("⚡ Flash")
        code_header.addWidget(self.btn_manual_compile)
        code_header.addWidget(self.btn_manual_flash)
        
        code_layout.addLayout(code_header)
        
        self.code_view = QPlainTextEdit()
        self.code_view.setLineWrapMode(QPlainTextEdit.LineWrapMode.NoWrap)
        mono = QFont("Consolas", 10)
        mono.setStyleHint(QFont.StyleHint.Monospace)
        self.code_view.setFont(mono)
        self.highlighter = CSyntaxHighlighter(self.code_view.document())
        code_layout.addWidget(self.code_view, 1)
        
        tabs.addTab(code_tab, "💻 Code")
        
        # Build log tab
        log_tab = QWidget()
        log_layout = QVBoxLayout(log_tab)
        self.log_view = QPlainTextEdit()
        self.log_view.setReadOnly(True)
        self.log_view.setFont(QFont("Consolas", 9))
        log_layout.addWidget(self.log_view)
        tabs.addTab(log_tab, "🔧 Build Log")
        
        # Errors tab
        err_tab = QWidget()
        err_layout = QVBoxLayout(err_tab)
        self.err_view = QPlainTextEdit()
        self.err_view.setReadOnly(True)
        self.err_view.setFont(QFont("Consolas", 9))
        self.err_view.setStyleSheet("QPlainTextEdit { color: #d32f2f; }")
        err_layout.addWidget(self.err_view)
        tabs.addTab(err_tab, "❌ Errors")
        
        return tabs

    def setup_status_bar(self):
        self.status = QStatusBar()
        self.status.setStyleSheet("""
            QStatusBar {
                background-color: #f5f5f5;
                border-top: 1px solid #e0e0e0;
                color: #666666;
                font-size: 10px;
            }
        """)
        
        # Progress bar for operations
        self.progress = QProgressBar()
        self.progress.setMaximum(0)  # Indeterminate progress
        self.progress.setVisible(False)
        self.progress.setStyleSheet("""
            QProgressBar {
                border: 1px solid #cccccc;
                border-radius: 4px;
                background-color: #f0f0f0;
                height: 20px;
            }
            QProgressBar::chunk {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                    stop:0 #4CAF50, stop:1 #45a049);
                border-radius: 4px;
            }
        """)
        
        self.status.addPermanentWidget(self.progress)
        self.setStatusBar(self.status)

    def setup_connections(self):
        self.btn_send.clicked.connect(self.on_send_prompt)
        self.btn_manual_compile.clicked.connect(self.on_manual_compile)
        self.btn_manual_flash.clicked.connect(self.on_manual_flash)
        self.btn_new.clicked.connect(self.on_new_project)
        self.btn_save.clicked.connect(self.on_save_project)
        self.btn_load.clicked.connect(self.on_load_project)

    # ----------------------- Core Functions -----------------------
    def add_chat_message(self, role, content, timestamp=None):
        message = ChatMessage(role, content, timestamp)
        # Insert before the stretch (second to last item)
        self.chat_layout.insertWidget(self.chat_layout.count() - 1, message)
        
        # Auto-scroll to bottom
        QTimer.singleShot(100, lambda: self.chat_scroll.verticalScrollBar().setValue(
            self.chat_scroll.verticalScrollBar().maximum()
        ))

    def set_processing_state(self, processing: bool):
        self.is_processing = processing
        self.btn_send.setEnabled(not processing)
        self.prompt_edit.setEnabled(not processing)
        self.progress.setVisible(processing)
        
        if not processing:
            self.step_indicator.update_step("✅ Ready for next request")
            self.step_indicator.update_substep("Enter a new prompt to continue")

    def create_new_project(self):
        self.project = self.pm.create_project()
        # Only add chat message if UI is set up
        if hasattr(self, 'chat_layout'):
            self.add_chat_message("system", f"🆕 New project created: {os.path.basename(self.project['root'])}")

    # ----------------------- Event Handlers -----------------------
    def on_send_prompt(self):
        prompt = self.prompt_edit.toPlainText().strip()
        if not prompt:
            QMessageBox.warning(self, "Missing Prompt", "Please enter a description of what you want your STM32 to do.")
            return
        
        if self.is_processing:
            return
        
        # Clear previous content
        self.code_view.clear()
        self.log_view.clear()
        self.err_view.clear()
        
        # Add user message to chat
        self.add_chat_message("user", prompt)
        self.prompt_edit.clear()
        
        # Start automated process
        self.set_processing_state(True)
        worker = AutomatedWorker(self, prompt)
        
        # Connect signals
        worker.signals.progress.connect(self.step_indicator.update_step)
        worker.signals.sub_progress.connect(self.step_indicator.update_substep)
        worker.signals.step_complete.connect(lambda msg: self.add_chat_message("system", msg))
        worker.signals.result.connect(self.on_automation_result)
        worker.signals.error.connect(self.on_automation_error)
        worker.signals.finished.connect(lambda: self.set_processing_state(False))
        
        self.threadpool.start(worker)

    def on_automation_result(self, result):
        # Display AI response
        ai_result = result['ai_result']
        explanation = ai_result.get('explanation', 'Code generated successfully')
        model = ai_result.get('model', 'Unknown')
        
        self.add_chat_message("assistant", f"🤖 Model: {model}\n\n{explanation}")
        
        # Show generated code
        code = result['code']
        self.code_view.setPlainText(code)
        
        # Save to project
        self.pm.append_history(self.project, {"role": "user", "content": self.prompt_edit.toPlainText().strip()})
        self.pm.append_history(self.project, {"role": "assistant", "content": code})
        
        # Automatically start compilation
        QTimer.singleShot(1000, self.auto_compile)

    def on_automation_error(self, error_msg):
        self.add_chat_message("system", f"❌ Error occurred: {error_msg}")

    def auto_compile(self):
        """Automatically compile after code generation"""
        if not self.project:
            return
            
        self.step_indicator.update_step("⚙️ Compiling Code")
        self.step_indicator.update_substep("Running GCC compiler...")
        
        self.builder = BuildRunner(self.project["root"])
        self.builder.stdout.connect(self.append_log)
        self.builder.stderr.connect(self.append_log)
        self.builder.finished.connect(self.on_auto_build_finished)
        self.builder.start()

    def on_auto_build_finished(self, exit_code):
        """Handle automatic build completion"""
        errors = parse_gcc_errors(self.log_view.toPlainText())
        self.show_errors(errors)
        
        if exit_code == 0 and not errors:
            self.add_chat_message("system", "✅ Compilation successful! Binary ready for flashing.")
            self.step_indicator.update_step("✅ Ready to Flash")
            self.step_indicator.update_substep("Click 'Flash' to program your STM32 or send another prompt")
        else:
            self.add_chat_message("system", f"❌ Compilation failed with {len(errors)} errors. You can send the errors back to AI for fixing.")
            self.step_indicator.update_step("❌ Compilation Failed")
            self.step_indicator.update_substep("Check the Errors tab for details")

    def on_manual_compile(self):
        """Manual compile button"""
        if not self.project:
            return
        self.auto_compile()

    def on_manual_flash(self):
        """Manual flash button"""
        if not self.project:
            return
        
        bin_path = self.pm.guess_firmware_bin(self.project)
        if not os.path.exists(bin_path):
            QMessageBox.warning(self, "No Firmware", "Please compile the code first. No firmware binary found.")
            return
        
        self.step_indicator.update_step("⚡ Flashing Hardware")
        self.step_indicator.update_substep("Programming STM32 microcontroller...")
        
        self.flasher = HardwareFlasher(method="stlink")
        self.flasher.stdout.connect(self.append_log)
        self.flasher.stderr.connect(self.append_log)
        self.flasher.finished.connect(self.on_flash_finished)
        self.flasher.flash(bin_path)

    def on_flash_finished(self, exit_code):
        if exit_code == 0:
            self.add_chat_message("system", "🎉 Flashing successful! Your STM32 is now running the generated code.")
            self.step_indicator.update_step("🎉 Success!")
            self.step_indicator.update_substep("STM32 programmed successfully")
        else:
            self.add_chat_message("system", "❌ Flashing failed. Check hardware connection and try again.")
            self.step_indicator.update_step("❌ Flashing Failed")
            self.step_indicator.update_substep("Check Build Log for error details")

    def on_new_project(self):
        self.create_new_project()
        self.code_view.clear()
        self.log_view.clear()
        self.err_view.clear()
        # Clear chat history
        for i in reversed(range(self.chat_layout.count() - 1)):  # Keep the stretch
            child = self.chat_layout.itemAt(i).widget()
            if child:
                child.deleteLater()

    def on_save_project(self):
        if not self.project:
            return
        filename, _ = QFileDialog.getSaveFileName(
            self, "Save Project", 
            os.path.join(os.getcwd(), f"stm32_project_{datetime.now().strftime('%Y%m%d_%H%M%S')}.json"),
            "Project Files (*.json)"
        )
        if filename:
            self.pm.export_project(self.project, filename)
            self.status.showMessage(f"Project saved: {os.path.basename(filename)}", 3000)
            self.add_chat_message("system", f"💾 Project saved as: {os.path.basename(filename)}")

    def on_load_project(self):
        filename, _ = QFileDialog.getOpenFileName(
            self, "Load Project", os.getcwd(), "Project Files (*.json)"
        )
        if filename:
            try:
                self.project = self.pm.import_project(filename)
                code = self.pm.load_code(self.project)
                self.code_view.setPlainText(code or "")
                
                # Reload chat history
                for i in reversed(range(self.chat_layout.count() - 1)):
                    child = self.chat_layout.itemAt(i).widget()
                    if child:
                        child.deleteLater()
                
                # Add history messages
                history = self.project.get("history", [])
                for msg in history:
                    role = msg.get("role", "system")
                    content = msg.get("content", "")
                    self.add_chat_message(role, content)
                
                self.status.showMessage(f"Project loaded: {os.path.basename(filename)}", 3000)
                self.add_chat_message("system", f"📂 Project loaded: {os.path.basename(filename)}")
                
            except Exception as e:
                QMessageBox.critical(self, "Load Error", f"Failed to load project: {str(e)}")

    # ----------------------- Helper Methods -----------------------
    def append_log(self, text):
        """Append text to build log"""
        self.log_view.appendPlainText(text.rstrip())

    def show_errors(self, errors):
        """Display compilation errors in the errors tab"""
        if not errors:
            self.err_view.setPlainText("✅ No errors found")
            return
        
        error_lines = ["🔍 Compilation Errors Found:\n" + "="*50 + "\n"]
        for i, error in enumerate(errors, 1):
            file_info = error.get('file', 'unknown')
            line_info = error.get('line', '?')
            column_info = error.get('column', '?')
            level = error.get('level', 'error').upper()
            message = error.get('message', 'Unknown error')
            
            error_lines.append(f"#{i} [{level}] {file_info}:{line_info}:{column_info}")
            error_lines.append(f"    └─ {message}")
            error_lines.append("")
        
        self.err_view.setPlainText("\n".join(error_lines))


def apply_dark_theme(app):
    """Apply a modern dark theme to the application"""
    app.setStyle('Fusion')
    palette = QPalette()
    
    # Dark theme colors
    palette.setColor(QPalette.ColorRole.Window, QColor(53, 53, 53))
    palette.setColor(QPalette.ColorRole.WindowText, QColor(255, 255, 255))
    palette.setColor(QPalette.ColorRole.Base, QColor(25, 25, 25))
    palette.setColor(QPalette.ColorRole.AlternateBase, QColor(53, 53, 53))
    palette.setColor(QPalette.ColorRole.ToolTipBase, QColor(0, 0, 0))
    palette.setColor(QPalette.ColorRole.ToolTipText, QColor(255, 255, 255))
    palette.setColor(QPalette.ColorRole.Text, QColor(255, 255, 255))
    palette.setColor(QPalette.ColorRole.Button, QColor(53, 53, 53))
    palette.setColor(QPalette.ColorRole.ButtonText, QColor(255, 255, 255))
    palette.setColor(QPalette.ColorRole.BrightText, QColor(255, 0, 0))
    palette.setColor(QPalette.ColorRole.Link, QColor(42, 130, 218))
    palette.setColor(QPalette.ColorRole.Highlight, QColor(42, 130, 218))
    palette.setColor(QPalette.ColorRole.HighlightedText, QColor(0, 0, 0))
    
    app.setPalette(palette)


def main():
    """Main application entry point"""
    app = QApplication(sys.argv)
    app.setApplicationName("STM32 AI Assistant")
    app.setApplicationVersion("2.0")
    app.setOrganizationName("STM32 Development Tools")
    
    # Uncomment the next line if you prefer dark theme
    # apply_dark_theme(app)
    
    # Set application icon if available
    try:
        app.setWindowIcon(QPixmap("icon.png"))  # Add your icon file
    except:
        pass
    
    # Create and show main window
    window = MainWindow()
    window.show()
    
    # Add welcome message
    window.add_chat_message("system", 
        "🚀 Welcome to STM32 AI Assistant!\n\n"
        "This tool automatically converts your natural language descriptions into working STM32 C code. "
        "Just describe what you want your microcontroller to do, and I'll handle the rest:\n\n"
        "• ✨ Enhance your prompt with technical details\n"
        "• 🤖 Generate optimized C code using AI\n"
        "• ⚙️ Automatically compile with GCC\n"
        "• ⚡ Flash directly to your STM32 board\n\n"
        "Try something like: 'Blink LED on PA5 every 1 second' or 'Read ADC from pin PA0 and print to UART'"
    )
    
    sys.exit(app.exec())


if __name__ == "__main__":
    main()
