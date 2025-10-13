# 1. Install Libraries (Run this in your WSL terminal if you haven't yet)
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

# Initialize HuggingFace Embeddings (FREE, runs locally, no API key needed)
print("Initializing embeddings model (this may take a moment on first run)...")
embeddings = HuggingFaceEmbeddings(
    model_name="sentence-transformers/all-MiniLM-L6-v2",  # Fast and efficient
    model_kwargs={'device': 'cpu'}  # Use 'cuda' if you have GPU
)
print("✅ Embeddings model loaded.")

# --- Load JSON Pin Configuration ---
json_file_path = "./Pin_configuration.json"

def load_json_as_documents(file_path):
    """Load JSON file and convert each entry to a Document"""
    with open(file_path, 'r') as f:
        data = json.load(f)
    
    documents = []
    # Handle both array and single object
    items = data if isinstance(data, list) else [data]
    
    for idx, item in enumerate(items):
        # Create readable content from the JSON object
        content = "\n".join([f"{k}: {v}" for k, v in item.items()])
        doc = Document(
            page_content=content,
            metadata={"source": file_path, "index": idx, **item}
        )
        documents.append(doc)
    
    return documents

pin_docs = load_json_as_documents(json_file_path)
print(f"1. Loaded {len(pin_docs)} pin configuration entries.")

# --- Load Project Environment Text File ---
text_file_path = "./STM32F0_Project_Enviroment.txt"

# Load the document
project_loader = TextLoader(text_file_path)
project_docs = project_loader.load()

# Initialize the text splitter
text_splitter = RecursiveCharacterTextSplitter(
    chunk_size=1000,   # Large enough to capture a full section/topic
    chunk_overlap=200, # Overlap to maintain context between chunks
    separators=["\n\n", "\n", " ", ""]
)

project_chunks = text_splitter.split_documents(project_docs)
print(f"2. Split Project Reference into {len(project_chunks)} chunks.")

# --- Load Reusable Code Files ---
code_dir_path = "./reusable_code"

# Load all .c files in the directory
code_loader = DirectoryLoader(
    path=code_dir_path,
    glob="**/*.c",
    loader_cls=TextLoader
)

code_docs = code_loader.load()
print(f"3. Loaded {len(code_docs)} reusable code examples (one document per file).")

# --- Combine and Index All Documents ---
all_documents = pin_docs + project_chunks + code_docs
print(f"\n📊 Total documents ready for indexing: {len(all_documents)}")

# Create and persist the Vector Store
print("\n⏳ Creating vector store and generating embeddings...")
vectorstore = Chroma.from_documents(
    documents=all_documents,
    embedding=embeddings,
    persist_directory=PERSIST_DIR
)

print("-" * 60)
print(f"✅ RAG Indexing COMPLETE!")
print(f"📁 Data stored in ChromaDB at: {PERSIST_DIR}")
print(f"📝 Total indexed chunks: {len(all_documents)}")
print(f"   - Pin configs: {len(pin_docs)}")
print(f"   - Project docs: {len(project_chunks)}")
print(f"   - Code examples: {len(code_docs)}")
print("-" * 60)