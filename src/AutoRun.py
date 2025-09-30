import subprocess
import os
import sys

def build_and_flash_stm32():
    """
    Builds, flashes, and cleans an STM32 project using its Makefile.
    This script assumes the project's Makefile is located in
    "/home/magzm/ChatAI/TRY2/".
    """
    # Define the project directory
    project_path = "/home/magzm/ChatAI/TRY2"

    # Verify the project path exists before proceeding
    if not os.path.isdir(project_path):
        print(f"Error: The project directory '{project_path}' does not exist.")
        sys.exit(1)

    # Change the current working directory to the project path
    print(f"Navigating to project directory: {project_path}")
    os.chdir(project_path)
    
    # List of commands to execute in sequence
    commands = [
        "make",
        "make flash",
        "make clean"
    ]

    for command in commands:
        print(f"\nRunning command: {command}...")
        try:
            # The 'make' command and its arguments should be passed as a list.
            # `check=True` raises an exception if the command fails.
            # `text=True` ensures output is captured as a string.
            # `capture_output=True` captures stdout and stderr.
            result = subprocess.run(command.split(), check=True, text=True, capture_output=True)
            print("Command output:")
            print(result.stdout)
            
            # Check for any standard error output even if the command succeeded
            if result.stderr:
                print("Command stderr (potential warnings):")
                print(result.stderr)
                
        except subprocess.CalledProcessError as e:
            # This block handles commands that return a non-zero exit code (an error)
            print(f"An error occurred while running '{command}':")
            print(f"Return code: {e.returncode}")
            print("Standard output:")
            print(e.stdout)
            print("Standard error:")
            print(e.stderr)
            sys.exit(1)  # Exit the script with an error code

        except FileNotFoundError:
            # This handles the case where the 'make' command is not found
            print(f"Error: Command '{command.split()[0]}' not found.")
            print("Please ensure 'make' and your STM32 toolchain are installed and in your system's PATH.")
            sys.exit(1)

    print("\nAll commands executed successfully! 🎉")

if __name__ == '__main__':
    build_and_flash_stm32()
