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

# Auto-switch to virtual environment if not active
"""if os.path.exists(VENV_PYTHON) and sys.executable != VENV_PYTHON:
    cmd = [VENV_PYTHON, __file__] + sys.argv[1:]
    subprocess.run(cmd)
    sys.exit(0)"""

# Change working directory to RAG so chroma_db resolves correctly
os.chdir(RAG_DIR)
sys.path.insert(0, RAG_DIR)

from find_multi import augment_prompt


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
        else:
            clean_output = "[ERROR] Could not extract enhanced prompt."

        return clean_output

    except Exception as e:
        return f"[ERROR] Failed to enhance prompt: {e}"


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python prompt_enhancer.py '<your prompt here>'")
        sys.exit(1)

    user_prompt = " ".join(sys.argv[1:])
    result = enhance_prompt(user_prompt)
    print(result)
