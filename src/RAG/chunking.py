# pip install langchain langchain-community chromadb sentence-transformers

import os
import json
from langchain_community.vectorstores import Chroma
from langchain_community.embeddings import HuggingFaceEmbeddings
from langchain.text_splitter import RecursiveCharacterTextSplitter
from langchain_community.document_loaders import TextLoader, DirectoryLoader
from langchain.schema import Document

# --- Configuration ---
PERSIST_DIR = "./chroma_db"

# Initialize Jina Embeddings
print("Initializing Jina embeddings model (first run may take a moment)...")
embeddings = HuggingFaceEmbeddings(
    model_name="jinaai/jina-embeddings-v2-base-en",
    model_kwargs={'device': 'cpu'}
)
print("✅ Embeddings model loaded.")


# --- Enhanced JSON Loader (with metadata fix) ---
def load_pin_json(file_path):
    """
    Load JSON describing pins, functions, aliases, and categories.
    Converts lists into comma-separated strings for Chroma metadata compatibility.
    """
    with open(file_path, "r") as f:
        data = json.load(f)

    if not isinstance(data, list):
        raise ValueError("JSON must contain a list of pin entries.")

    documents = []

    for idx, entry in enumerate(data):
        pin = entry.get("pin", "Unknown")
        functions = entry.get("functions", [])
        aliases = entry.get("aliases", [])
        category = entry.get("category", "General")

        # Convert lists to comma-separated strings
        func_text = ", ".join(functions) if isinstance(functions, list) else str(functions)
        alias_text = ", ".join(aliases) if isinstance(aliases, list) else str(aliases)

        # Build a rich text body for embedding
        rich_content = f"""
Pin Configuration Entry:
Pin: {pin}
Category: {category}
Aliases: {alias_text}
Functions: {func_text}

Searchable Context:
- {pin} belongs to category: {category}
- {pin} is used for {alias_text if alias_text != 'None' else 'general I/O'}
- {pin} supports functions: {func_text}
- Use {pin} when configuring {category.lower()} or related functionality
""".strip()

        doc = Document(
            page_content=rich_content,
            metadata={
                "source": file_path,
                "index": idx,
                "pin": pin,
                "functions": func_text,   # string now
                "aliases": alias_text,    # string now
                "category": category,
                "doc_type": "pins",
            },
        )
        documents.append(doc)

    return documents


# --- Load JSON Pin Configuration ---
json_file_path = "./Pins.json"
pin_docs = load_pin_json(json_file_path)
print(f"1. Loaded {len(pin_docs)} pin configuration entries with enhanced searchability.")


# --- Load Project Environment Reference ---
"""text_file_path = "./STM32F0_Project_Enviroment.txt"
project_loader = TextLoader(text_file_path)
project_docs = project_loader.load()

text_splitter = RecursiveCharacterTextSplitter(
    chunk_size=800,
    chunk_overlap=100,
    separators=["\n\n", "\n", " ", ""],
)

project_chunks = text_splitter.split_documents(project_docs)
for chunk in project_chunks:
    chunk.metadata["doc_type"] = "project_doc"

print(f"2. Split Project Reference into {len(project_chunks)} chunks.")"""


# --- Load Reusable Code Examples ---
code_dir_path = "./reusable_code"
code_loader = DirectoryLoader(
    path=code_dir_path,
    glob="**/*.c",
    loader_cls=TextLoader,
)
code_docs = code_loader.load()

for doc in code_docs:
    doc.metadata["doc_type"] = "code_example"

print(f"3. Loaded {len(code_docs)} reusable code examples (one document per file).")


# --- Combine and Index All Documents ---
all_documents = pin_docs + project_chunks + code_docs
print(f"\n📊 Total documents ready for indexing: {len(all_documents)}")
print(f"   - Pin configs: {len(pin_docs)}")
print(f"   - Project docs: {len(project_chunks)}")
print(f"   - Code examples: {len(code_docs)}")

# Create and persist the Vector Store
print("\n⏳ Creating vector store and generating embeddings...")
vectorstore = Chroma.from_documents(
    documents=all_documents,
    embedding=embeddings,
    persist_directory=PERSIST_DIR,
)

print("-" * 60)
print("✅ RAG Indexing COMPLETE!")
print(f"📁 Data stored in ChromaDB at: {PERSIST_DIR}")
print(f"📝 Total indexed chunks: {len(all_documents)}")
print("-" * 60)
print("\n💡 Next steps:")
print("   1. Run 'python3 retriever.py' to test retrieval")
print("   2. JSON + code + docs now indexed with Jina embeddings")
print("-" * 60)
