# sendToAI.py

import os
import re
import anthropic


def query_ai(enhanced_prompt: str, model: str = "claude-sonnet-4-20250514"): 
    """
    Send the enhanced prompt to Claude and return (c_code, pin_explanation, config_notes).
    """
    # Initialize Anthropic client
    client = anthropic.Anthropic(api_key=os.getenv("ANTHROPIC_API_KEY"))

    # Send message to Claude
    response = client.messages.create(
        model=model,
        max_tokens=8000,  # Keep the increased token limit
        temperature=0,
        messages=[
            {"role": "user", "content": enhanced_prompt}
        ]
    )

    output = response.content[0].text

    # Extract all three sections
    c_code = extract_c_code(output)
    pin_explanation = extract_pin_explanation(output)
    config_notes = extract_config_notes(output)

    return c_code, pin_explanation, config_notes


def extract_c_code(output: str) -> str:
    """Extract C code from [C_CODE] section with markdown fence handling."""
    code_match = re.search(r"\[C_CODE\](.*?)\[/C_CODE\]", output, re.DOTALL)
    c_code = ""
    
    if code_match:
        c_code_raw = code_match.group(1).strip()
        
        # Strip the leading Markdown fence (e.g., ```c or ```cpp)
        # Handle both ```c and ```cpp and any other language identifiers
        c_code = re.sub(r"^\s*```[a-zA-Z0-9+]*\s*\n", "", c_code_raw, 1)
        
        # Strip the trailing Markdown fence (```)
        c_code = re.sub(r"\s*```\s*$", "", c_code, 1).strip()
        
        # Additional cleanup for any remaining whitespace
        c_code = c_code.strip()
    
    return c_code


def extract_pin_explanation(output: str) -> str:
    """Extract pin explanation from [PIN_EXPLANATION] section."""
    pins_match = re.search(r"\[PIN_EXPLANATION\](.*?)\[/PIN_EXPLANATION\]", output, re.DOTALL)
    pin_explanation = pins_match.group(1).strip() if pins_match else ""
    
    # Clean up any markdown formatting that might be inside
    pin_explanation = re.sub(r"\*\*(.*?)\*\*", r"\1", pin_explanation)  # Remove bold markdown
    pin_explanation = pin_explanation.strip()
    
    return pin_explanation


def extract_config_notes(output: str) -> str:
    """Extract configuration notes from [CONFIGURATION_NOTES] section."""
    config_match = re.search(r"\[CONFIGURATION_NOTES\](.*?)\[/CONFIGURATION_NOTES\]", output, re.DOTALL)
    config_notes = config_match.group(1).strip() if config_match else ""
    
    # Clean up any markdown formatting
    config_notes = re.sub(r"\*\*(.*?)\*\*", r"\1", config_notes)  # Remove bold markdown
    config_notes = config_notes.strip()
    
    return config_notes


def query_ai_raw(enhanced_prompt: str, model: str = "claude-sonnet-4-20250514"):
    """
    Alternative version that returns just the complete response (single return value).
    Useful for debugging.
    """
    client = anthropic.Anthropic(api_key=os.getenv("ANTHROPIC_API_KEY"))

    response = client.messages.create(
        model=model,
        max_tokens=8000,
        temperature=0,
        messages=[
            {"role": "user", "content": enhanced_prompt}
        ]
    )

    return response.content[0].text


def debug_extraction(complete_response: str):
    """
    Debug function to test extraction on a response.
    """
    print("DEBUG EXTRACTION:")
    print("=" * 50)
    
    c_code = extract_c_code(complete_response)
    pin_explanation = extract_pin_explanation(complete_response)
    config_notes = extract_config_notes(complete_response)
    
    print(f"C_CODE length: {len(c_code)} characters")
    print(f"PIN_EXPLANATION length: {len(pin_explanation)} characters") 
    print(f"CONFIG_NOTES length: {len(config_notes)} characters")
    
    print("\nC_CODE preview:")
    print(c_code[:200] + "..." if len(c_code) > 200 else c_code)
    
    print("\nPIN_EXPLANATION preview:")
    print(pin_explanation[:200] + "..." if len(pin_explanation) > 200 else pin_explanation)
    
    print("\nCONFIG_NOTES preview:")
    print(config_notes[:200] + "..." if len(config_notes) > 200 else config_notes)
    
    return c_code, pin_explanation, config_notes