# AutoRun.py (Modified)
import subprocess
import os
import sys

def build_and_flash_stm32():
    """
    Builds, flashes, and cleans an STM32 project using its Makefile.
    Returns (success: bool, output: str)
    """
    # Define the project directory
    project_path = "/home/magzm/ChatAI/TRY2"

    # Verify the project path exists before proceeding
    if not os.path.isdir(project_path):
        return False, f"Error: The project directory '{project_path}' does not exist."

    # Change the current working directory to the project path
    output_lines = []
    output_lines.append(f"Navigating to project directory: {project_path}")
    os.chdir(project_path)
    
    # List of commands to execute in sequence
    commands = [
        "make",
        "make flash",
        "make clean"
    ]

    for command in commands:
        output_lines.append(f"\nRunning command: {command}...")
        try:
            result = subprocess.run(command.split(), check=True, text=True, capture_output=True)
            output_lines.append("Command output:")
            output_lines.append(result.stdout)
            
            # Check for any standard error output even if the command succeeded
            if result.stderr:
                output_lines.append("Command stderr (potential warnings):")
                output_lines.append(result.stderr)
                
        except subprocess.CalledProcessError as e:
            output_lines.append(f"An error occurred while running '{command}':")
            output_lines.append(f"Return code: {e.returncode}")
            output_lines.append("Standard output:")
            output_lines.append(e.stdout)
            output_lines.append("Standard error:")
            output_lines.append(e.stderr)
            return False, "\n".join(output_lines)

        except FileNotFoundError as e:
            output_lines.append(f"Error: Command '{command.split()[0]}' not found.")
            output_lines.append("Please ensure 'make' and your STM32 toolchain are installed and in your system's PATH.")
            return False, "\n".join(output_lines)

    output_lines.append("\nAll commands executed successfully! 🎉")
    return True, "\n".join(output_lines)