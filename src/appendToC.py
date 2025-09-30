# appendToC.py (Modified)
import os

def append_code(c_code: str, filename: str = "main.c"):
    """
    Append C code to the specified file.
    NOTE: This version OVERWRITES the file if it exists.
    """
    if not c_code.strip():
        print("[append.py] No code provided, nothing to append.")
        return
    
    # Default path logic (kept for completeness)
    if filename is None or filename == "main.c":
        # Get the directory where this script is located
        script_dir = os.path.dirname(os.path.abspath(__file__))
        # Build the path to main.c
        filename = os.path.join(script_dir, "TRY2", "Core", "Src", "main.c")
    
    # Ensure the directory exists
    # (Note: This logic is still necessary if 'filename' contains a directory path)
    os.makedirs(os.path.dirname(filename), exist_ok=True)
    
    # --- CRITICAL CHANGE IS HERE ---
    # Use "w" (write) mode. This will:
    # 1. Create the file if it doesn't exist.
    # 2. TRUNCATE (clear) the file if it does exist.
    with open(filename, "w") as f:
        # Write the initial content (which acts as the file's new starting point)
        f.write("// main.c - auto-generated code sections\n\n")
        
        # Write the AI-generated code
        f.write("\n\n// === AI Generated Code ===\n")
        f.write(c_code)
        f.write("\n// === End AI Generated Code ===\n")
    # ------------------------------
    
    print(f"[append.py] Code written successfully to {filename} (File Overwritten).")
