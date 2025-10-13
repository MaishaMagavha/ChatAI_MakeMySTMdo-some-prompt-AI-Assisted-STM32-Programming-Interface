import os
from langchain_community.vectorstores import Chroma
from langchain_community.embeddings import HuggingFaceEmbeddings


# --- Configuration ---
PERSIST_DIR = "./chroma_db"

# Initialize Jina Embeddings
embeddings = HuggingFaceEmbeddings(
    model_name="jinaai/jina-embeddings-v2-base-en",
    model_kwargs={'device': 'cpu'}
)


def retrieve_context(db, query, k_pin=5, k_code=3):
    """
    Retrieves pin configurations first (priority), then relevant code examples.
    """
    # 1. Retrieve pin configurations first
    pin_retriever = db.as_retriever(
        search_type="mmr",
        search_kwargs={"k": k_pin, "fetch_k": 20},
        filter={"doc_type": "pin_config"}
    )
    pin_docs = pin_retriever.invoke(query)

    # 2. Retrieve code examples next
    code_retriever = db.as_retriever(
        search_type="mmr",
        search_kwargs={"k": k_code, "fetch_k": 20},
        filter={"doc_type": "code_example"}
    )
    code_docs = code_retriever.invoke(query)

    return pin_docs, code_docs


def augment_prompt(user_query: str, k_pin: int = 5, k_code: int = 3) -> str:
    """
    Builds the enhanced prompt for the AI using prioritized pin and code context.
    """

    db = Chroma(persist_directory=PERSIST_DIR, embedding_function=embeddings)

    pin_docs, code_docs = retrieve_context(db, user_query, k_pin, k_code)

    # Extract available pins
    available_pins = []
    for doc in pin_docs:
        meta = doc.metadata
        pin_info = f"{meta.get('pin', 'N/A')} - {meta.get('peripheral', 'N/A')} ({meta.get('function_type', 'N/A')})"
        available_pins.append(pin_info)

    # Format pin context
    pin_context = ""
    if pin_docs:
        pin_context = "\n".join([doc.page_content for doc in pin_docs])

    # Format code context
    code_context = ""
    if code_docs:
        code_context = "\n".join([doc.page_content for doc in code_docs])

    # Available pins list
    available_pins_text = (
        "\n".join([f"  - {pin}" for pin in available_pins])
        if available_pins
        else "  - No specific pin configurations found in context"
    )

    # --- Construct final clean prompt ---
    enhanced_prompt = f"""USER REQUEST: {user_query}
Enhanced Prompt sent to AI:
 
{user_query}

You are an expert STM32F051C6TX embedded programmer. Your task is to generate full, production-ready embedded C code.

AVAILABLE PINS FOR THIS PROJECT:
{available_pins_text}


CRITICAL INSTRUCTIONS:
1. MCU: STM32F051C6TX with HAL drivers 
2. Use ONLY the pins listed above 
3. Follow code patterns from the REUSABLE CODE EXAMPLES section for context 
4. Place all new code within USER CODE sections: /* USER CODE BEGIN ... */ and /* USER CODE END ... */
5. Include all necessary #includes, #defines, and function declarations
6. Write complete, compilable code - not pseudocode or snippets

Return your response in the following format:

[C_CODE]
<your complete C code here>
[/C_CODE]

[PIN_EXPLANATION]
<list each pin used, its GPIO port, and its purpose>
[/PIN_EXPLANATION]


CONTEXT FOR CODE GENERATION:
{pin_context}

{code_context}
"""
    return enhanced_prompt


if __name__ == "__main__":
    # Example test
    user_request = "Write code to toggle an LED2 every 500ms"
    prompt = augment_prompt(user_request)
    print(prompt)
