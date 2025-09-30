# sendToAI.py

import os
import re
import anthropic


def query_ai(enhanced_prompt: str, model: str = "claude-sonnet-4-20250514"): 
    """
    Send the enhanced prompt to Claude and return (c_code, pin_explanation).
    """

    # Initialize Anthropic client
    client = anthropic.Anthropic(api_key=os.getenv("ANTHROPIC_API_KEY"))

    # Send message to Claude
    response = client.messages.create(
        model=model,
        max_tokens=2000,
        temperature=0,
        messages=[
            {"role": "user", "content": enhanced_prompt}
        ]
    )

    output = response.content[0].text

    # Extract C code
    code_match = re.search(r"\[C_CODE\](.*?)\[/C_CODE\]", output, re.DOTALL)
    c_code = ""
    if code_match:
        c_code_raw = code_match.group(1).strip()
        
        # Strip the leading Markdown fence (e.g., ```c or ```cpp)
        # Using a more general regex to catch various language identifiers
        c_code = re.sub(r"^\s*```[a-zA-Z0-9]*\n", "", c_code_raw, 1)
        
        # Strip the trailing Markdown fence (```)
        c_code = re.sub(r"\s*```\s*$", "", c_code, 1).strip()
    # Extract pin explanation
    pins_match = re.search(r"\[PIN_EXPLANATION\](.*?)\[/PIN_EXPLANATION\]", output, re.DOTALL)
    pin_explanation = pins_match.group(1).strip() if pins_match else ""

    return c_code, pin_explanation
