import os
import json
import re
from langchain_community.vectorstores import Chroma
from langchain_community.embeddings import HuggingFaceEmbeddings
from langchain.schema import Document

PERSIST_DIR = "./chroma_db"

print("Initializing embeddings...")
embeddings = HuggingFaceEmbeddings(
    model_name="jinaai/jina-embeddings-v2-base-en",
    model_kwargs={'device': 'cpu'}
)
print("✅ Embeddings loaded.\n")


def generate_pin_tags(pin, functions, aliases, category):
    """Generate comprehensive search tags for a pin."""
    tags = set()
    
    # Basic identifiers (UPPERCASE for matching)
    tags.add(pin.lower())
    tags.add(pin.upper())
    
    # Port and pin number
    match = re.match(r'([A-Z]+)(\d+)', pin.upper())
    if match:
        port, num = match.groups()
        tags.add(f"port{port.lower()}")
        tags.add(f"pin{num}")
        tags.add(f"{port.lower()}{num}")
    
    # Aliases (UPPERCASE for matching LED0, LED2, etc.)
    for alias in aliases:
        if alias:
            tags.add(alias.lower())
            tags.add(alias.upper())
            if 'LED' in alias.upper():
                tags.update(['led', 'light', 'indicator', 'output'])
            if 'SW' in alias.upper():
                tags.update(['button', 'switch', 'input'])
    
    # Category
    tags.add(category.lower())
    
    # Function-based tags
    for func in functions:
        if func:
            func_lower = func.lower()
            tags.add(func_lower)
            
            if 'gpio_output' in func_lower:
                tags.update(['gpio', 'output', 'write', 'digital'])
            if 'gpio_input' in func_lower:
                tags.update(['gpio', 'input', 'read', 'digital'])
            if 'adc' in func_lower:
                tags.update(['adc', 'analog', 'sensor', 'measure'])
            if 'dac' in func_lower:
                tags.update(['dac', 'analog', 'output'])
            if 'tim' in func_lower or 'timer' in func_lower:
                tags.update(['timer', 'pwm', 'periodic', 'delay'])
            if 'spi' in func_lower:
                tags.update(['spi', 'serial', 'master', 'slave'])
            if 'i2c' in func_lower:
                tags.update(['i2c', 'serial', 'bus'])
            if 'uart' in func_lower or 'usart' in func_lower:
                tags.update(['uart', 'usart', 'serial', 'communication'])
    
    return list(tags)


def load_pin_json_with_tags(file_path):
    """Load pins and generate documents."""
    with open(file_path, 'r') as f:
        pins_data = json.load(f)
    
    documents = []
    peripherals = {}
    
    # Individual pins
    for pin_item in pins_data:
        pin = pin_item['pin']
        functions = pin_item['functions']
        aliases = pin_item['aliases']
        category = pin_item['category']
        description = pin_item.get('description', '')
        
        tags = generate_pin_tags(pin, functions, aliases, category)
        
        # Build rich content
        alias_str = ', '.join(aliases) if aliases else 'None'
        func_str = ', '.join(functions)
        
        content = f"""Pin: {pin}
Aliases: {alias_str}
Category: {category}
Functions: {func_str}
Description: {description}

Search context: {pin} ({alias_str}) is a {category} pin supporting {func_str}
"""
        
        doc = Document(
            page_content=content,
            metadata={
                'doc_type': 'pin_individual',
                'pin': pin,
                'functions': func_str,
                'aliases': alias_str,
                'category': category,
                'search_tags': ','.join(tags)
            }
        )
        documents.append(doc)
        
        # Track for grouping
        for func in functions:
            key = None
            if 'ADC' in func:
                key = 'ADC'
            elif 'DAC' in func:
                key = 'DAC'
            elif 'TIM' in func:
                key = 'TIMER'
            elif 'SPI' in func:
                key = 'SPI'
            elif 'I2C' in func:
                key = 'I2C'
            elif 'UART' in func or 'USART' in func:
                key = 'UART'
            elif 'GPIO_OUTPUT' in func:
                key = 'GPIO_OUTPUT'
            elif 'GPIO_INPUT' in func:
                key = 'GPIO_INPUT'
            
            if key:
                if key not in peripherals:
                    peripherals[key] = {'pins': [], 'tags': set()}
                peripherals[key]['pins'].append(pin)
                peripherals[key]['tags'].update(tags)
    
    # Grouped pins
    for periph, data in peripherals.items():
        pins_list = ', '.join(sorted(set(data['pins'])))
        
        content = f"""Peripheral Group: {periph}
Total Pins: {len(data['pins'])}
Available Pins: {pins_list}

All pins with {periph} capability: {pins_list}
"""
        
        doc = Document(
            page_content=content,
            metadata={
                'doc_type': 'pin_grouped',
                'peripheral': periph,
                'pins': pins_list,
                'search_tags': ','.join(list(data['tags']) + [periph.lower()])
            }
        )
        documents.append(doc)
    
    return documents


def generate_code_tags(filename, content, peripherals, operations):
    """Generate search tags for code files."""
    tags = set()
    
    # Filename tags
    base = filename.replace('.c', '').lower()
    tags.update(base.split('_'))
    tags.add(filename.lower())
    
    # Peripheral and operation tags
    for p in peripherals:
        tags.add(p.lower())
    for o in operations:
        tags.add(o.lower())
    
    # Special cases
    if 'timer' in filename.lower() and 'led' in filename.lower():
        tags.update(['500ms', 'blink', 'periodic', 'toggle'])
    
    if 'writepin' in filename.lower():
        tags.update(['simple', 'basic', 'output', 'set'])
    
    if 'gpio' in filename.lower() and 'output' in filename.lower():
        tags.update(['led', 'control', 'write'])
    
    # HAL functions
    hal_funcs = re.findall(r'HAL_\w+', content)
    for func in set(hal_funcs[:10]):
        tags.add(func.lower())
    
    return list(tags)


def extract_code_metadata(filename, content):
    """Extract metadata from code file."""
    metadata = {
        'purpose': filename.replace('.c', '').replace('_', ' '),
        'peripherals': [],
        'operations': []
    }
    
    # Try to extract from comments
    match = re.search(r'@brief\s+(.+)', content)
    if match:
        metadata['purpose'] = match.group(1).strip()
    
    # Infer peripherals from filename
    filename_upper = filename.upper()
    periph_map = {
        'ADC': 'ADC',
        'DAC': 'DAC',
        'GPIO': 'GPIO',
        'TIMER': 'TIMER',
        'TIM': 'TIMER',
        'SPI': 'SPI',
        'I2C': 'I2C',
        'UART': 'UART',
        'USART': 'UART',
        'DMA': 'DMA',
        'PWM': 'PWM'
    }
    
    for key, val in periph_map.items():
        if key in filename_upper:
            if val not in metadata['peripherals']:
                metadata['peripherals'].append(val)
    
    # Infer operations
    op_map = {
        'read': 'read',
        'write': 'write',
        'toggle': 'toggle',
        'interrupt': 'interrupt',
        'polling': 'polling',
        'dma': 'dma',
        'init': 'init',
        'tx': 'tx',
        'rx': 'rx',
        'transmit': 'transmit',
        'receive': 'receive'
    }
    
    filename_lower = filename.lower()
    for key, val in op_map.items():
        if key in filename_lower:
            if val not in metadata['operations']:
                metadata['operations'].append(val)
    
    return metadata


def load_code_files_with_tags(directory):
    """Load all C files and generate documents."""
    documents = []
    
    if not os.path.exists(directory):
        print(f"⚠️  Code directory not found: {directory}")
        return documents
    
    for filename in os.listdir(directory):
        if filename.endswith('.c'):
            filepath = os.path.join(directory, filename)
            
            try:
                with open(filepath, 'r', encoding='utf-8', errors='ignore') as f:
                    content = f.read()
                
                metadata = extract_code_metadata(filename, content)
                tags = generate_code_tags(
                    filename,
                    content,
                    metadata['peripherals'],
                    metadata['operations']
                )
                
                doc = Document(
                    page_content=content + "\n//--START--",
                    metadata={
                        'doc_type': 'code_example',
                        'filename': filename,
                        'purpose': metadata['purpose'],
                        'peripherals': ', '.join(metadata['peripherals']),
                        'operations': ', '.join(metadata['operations']),
                        'search_tags': ','.join(tags)
                    }
                )
                documents.append(doc)
                
            except Exception as e:
                print(f"⚠️  Error loading {filename}: {e}")
    
    return documents


def main():
    print("=" * 60)
    print("STARTING INDEXING")
    print("=" * 60)
    
    # Load pins
    json_file = "./Pins.json"
    pin_docs = load_pin_json_with_tags(json_file) if os.path.exists(json_file) else []
    
    # Load code
    code_dir = "./reusable_code"
    code_docs = load_code_files_with_tags(code_dir)
    
    all_docs = pin_docs + code_docs
    
    print(f"\nSUMMARY:")
    print(f"  Total: {len(all_docs)} documents")
    print(f"  - Individual pins: {len([d for d in all_docs if d.metadata.get('doc_type') == 'pin_individual'])}")
    print(f"  - Pin groups: {len([d for d in all_docs if d.metadata.get('doc_type') == 'pin_grouped'])}")
    print(f"  - Code examples: {len([d for d in all_docs if d.metadata.get('doc_type') == 'code_example'])}")
    
    if all_docs:
        print("\nCreating vector store...")
        
        # Clear old index
        if os.path.exists(PERSIST_DIR):
            import shutil
            shutil.rmtree(PERSIST_DIR)
        
        vectorstore = Chroma.from_documents(
            documents=all_docs,
            embedding=embeddings,
            persist_directory=PERSIST_DIR
        )
        
        print(f"\n✅ COMPLETE! Saved to {PERSIST_DIR}")
    else:
        print("\n⚠️  No documents to index")


if __name__ == "__main__":
    main()