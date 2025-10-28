# prompt_enhancer.py
import sys
import os
import subprocess
import re
import contextlib
import io

CURRENT_DIR = os.path.dirname(os.path.abspath(__file__))
RAG_DIR = os.path.join(CURRENT_DIR, "RAG")
VENV_PYTHON = os.path.join(RAG_DIR, "venv", "bin", "python")
REUSABLE_CODE_DIR = os.path.join(CURRENT_DIR, "reusable_code")

# Auto-switch to virtual environment if not active
"""if os.path.exists(VENV_PYTHON) and sys.executable != VENV_PYTHON:
    cmd = [VENV_PYTHON, __file__] + sys.argv[1:]
    subprocess.run(cmd)
    sys.exit(0)"""

# Change working directory to RAG so chroma_db resolves correctly
os.chdir(RAG_DIR)
sys.path.insert(0, RAG_DIR)

from find_multi import augment_prompt


def read_code_file(filename):
    """Read the content of a code file from the reusable_code directory."""
    try:
        filepath = os.path.join(REUSABLE_CODE_DIR, filename)
        if os.path.exists(filepath):
            with open(filepath, 'r', encoding='utf-8') as f:
                content = f.read().strip()
            return content
        else:
            return f"// File not found: {filename}"
    except Exception as e:
        return f"// Error reading {filename}: {str(e)}"


def enhance_prompt(raw_prompt: str) -> str:
    """Enhance a raw user prompt and return only the formatted result (without debug prints)."""
    try:
        # Suppress all stdout from find_multi prints
        with io.StringIO() as buf, contextlib.redirect_stdout(buf):
            full_output = augment_prompt(raw_prompt, k_pins=5, k_code=2, verbose=False)

        # Extract everything between "USER REQUEST:" and [/CONFIGURATION_NOTES]
        match = re.search(
            r"(USER REQUEST:.*?\[\/CONFIGURATION_NOTES\])",
            full_output,
            re.DOTALL
        )

        if match:
            clean_output = match.group(1).strip()
            
            # Extract code example filenames from the enhanced prompt
            code_examples = extract_code_examples(clean_output)
            
            # Add the actual code content to the prompt
            enhanced_with_code = add_code_content(clean_output, code_examples)
            return enhanced_with_code
        else:
            clean_output = "[ERROR] Could not extract enhanced prompt."
            return clean_output

    except Exception as e:
        return f"[ERROR] Failed to enhance prompt: {e}"


def extract_code_examples(enhanced_prompt):
    """Extract code example filenames from the enhanced prompt."""
    code_examples = []
    
    # Look for code example sections in the enhanced prompt
    example_pattern = r"(\d+)\.\s+([\w_]+\.c)"
    matches = re.findall(example_pattern, enhanced_prompt)
    
    for number, filename in matches:
        code_examples.append(filename)
    
    return code_examples


def add_code_content(enhanced_prompt, code_examples):
    """Add the actual code content to the enhanced prompt."""
    if not code_examples:
        return enhanced_prompt
    
    # Find where to insert the code examples (before CRITICAL INSTRUCTIONS)
    instructions_match = re.search(r"CRITICAL INSTRUCTIONS:", enhanced_prompt)
    if not instructions_match:
        return enhanced_prompt
    
    insert_position = instructions_match.start()
    
    # Build the code examples section
    code_section = "\n\nACTUAL CODE EXAMPLES:\n"
    
    for i, filename in enumerate(code_examples, 1):
        code_content = read_code_file(filename)
        code_section += f"\n{i}. {filename}:\n```c\n{code_content}\n```\n"
    
    # Insert the code section before CRITICAL INSTRUCTIONS
    enhanced_with_code = (
        enhanced_prompt[:insert_position] + 
        code_section + 
        "\n" + 
        enhanced_prompt[insert_position:]
    )
    
    return enhanced_with_code


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python prompt_enhancer.py '<your prompt here>'")
        sys.exit(1)

    user_prompt = " ".join(sys.argv[1:])
    result = enhance_prompt(user_prompt)
    print(result)