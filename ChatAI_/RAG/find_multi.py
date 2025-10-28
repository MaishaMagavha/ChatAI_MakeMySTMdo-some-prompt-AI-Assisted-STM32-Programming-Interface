import os
import re
import time
import requests
from langchain_chroma import Chroma

PERSIST_DIR = "./chroma_db"

# ============================================================
# JINA EMBEDDINGS (API-BASED)
# ============================================================
class JinaEmbeddings:
    def __init__(self, model="jina-embeddings-v2-base-en"):
        self.api_key = os.getenv("JINA_API_KEY")
        self.model = model
        self.base_url = "https://api.jina.ai/v1/embeddings"
        
    def embed_documents(self, texts):
        headers = {
            "Authorization": f"Bearer {self.api_key}",
            "Content-Type": "application/json"
        }
        
        data = {
            "model": self.model,
            "input": texts
        }
        
        response = requests.post(self.base_url, headers=headers, json=data)
        response.raise_for_status()
        result = response.json()
        return [item["embedding"] for item in result["data"]]

    def embed_query(self, text):
        return self.embed_documents([text])[0]


print("Initializing Jina embeddings via API...")
embeddings = JinaEmbeddings()
print("✅ Jina Embeddings loaded.\n")


def extract_explicit_pins(query):
    """HIGH PRIORITY: Extract explicitly mentioned pins from query."""
    explicit_pins = set()
    
    # Match pin patterns: PA0, PB1, PC13, etc.
    pin_pattern = r'\bP[A-Z]\d{1,2}\b'
    pins_found = re.findall(pin_pattern, query.upper())
    explicit_pins.update(pins_found)
    
    # Match aliases: LED0, SW1, etc.
    alias_pattern = r'\b(LED\d+|SW\d+)\b'
    aliases_found = re.findall(alias_pattern, query.upper())
    explicit_pins.update(aliases_found)
    
    return list(explicit_pins)


def parse_component_requirements(query):
    """Precisely parse what components are needed and how many."""
    query_lower = query.lower()
    requirements = {
        'leds': [],
        'buttons': [],
        'adc_channels': [],
        'protocols': [],
        'explicit_pins': extract_explicit_pins(query)
    }
    
    # Enhanced number mapping with digits
    number_map = {
        'one': 1, 'two': 2, 'three': 3, 'four': 4, 'five': 5, 
        'six': 6, 'seven': 7, 'eight': 8, 'nine': 9,
        'multiple': 3, 'several': 3, 'both': 2, 'all': 8
    }
    
    # Count LEDs - IMPROVED PATTERN
    led_matches = re.findall(r'led\s*(\d+)', query_lower)
    led_count_matches = re.findall(r'(\d+)\s+led', query_lower)  # NEW: catches "4 LEDs"
    led_words = ['led', 'light']
    
    led_count = 0
    
    # Check for numeric counts like "4 LEDs"
    for count_match in led_count_matches:
        led_count = max(led_count, int(count_match))
    
    # Check for word counts like "four LEDs"  
    for word in led_words:
        if word in query_lower:
            for num_word, count in number_map.items():
                if (f"{num_word} {word}" in query_lower or 
                    f"{word} {num_word}" in query_lower or
                    f"{num_word}-{word}" in query_lower):
                    led_count = max(led_count, count)
                    break
            else:
                # Default to 1 if just "led" mentioned and no explicit count found
                if not led_matches and led_count == 0:
                    led_count = max(led_count, 1)
    
    # Add numeric LED matches (like LED0, LED1)
    for led_num in led_matches:
        requirements['leds'].append(f"LED{led_num}")
    
    # Add counted LEDs
    for i in range(led_count):
        requirements['leds'].append(f"LED{i}")
    
    # Remove duplicates
    requirements['leds'] = list(set(requirements['leds']))
    
    # Count buttons - SAME IMPROVEMENT FOR BUTTONS
    button_matches = re.findall(r'sw\s*(\d+)', query_lower)
    button_count_matches = re.findall(r'(\d+)\s+(?:button|sw|switch)', query_lower)  # NEW
    button_words = ['button', 'sw', 'switch']
    
    button_count = 0
    
    # Check for numeric counts
    for count_match in button_count_matches:
        button_count = max(button_count, int(count_match))
    
    for word in button_words:
        if word in query_lower:
            for num_word, count in number_map.items():
                if (f"{num_word} {word}" in query_lower or 
                    f"{word} {num_word}" in query_lower or
                    f"{num_word}-{word}" in query_lower):
                    button_count = max(button_count, count)
                    break
            else:
                if not button_matches and button_count == 0:
                    button_count = max(button_count, 1)
    
    for btn_num in button_matches:
        requirements['buttons'].append(f"SW{btn_num}")
    
    for i in range(button_count):
        requirements['buttons'].append(f"SW{i}")
    
    requirements['buttons'] = list(set(requirements['buttons']))
    
    # ADC channels
    adc_matches = re.findall(r'adc\s*(?:channel\s*)?(\d+)', query_lower)
    if adc_matches:
        requirements['adc_channels'] = [f"ADC_CH{ch}" for ch in adc_matches]
    elif 'adc' in query_lower:
        requirements['adc_channels'] = ['ADC_CH0']
    
    # Protocols - FIXED UART MAPPING
    if any(p in query_lower for p in ['spi', 'spi1']):
        requirements['protocols'].append('SPI1')
    if any(p in query_lower for p in ['uart', 'usart']):
        if 'usart1' in query_lower:
            requirements['protocols'].append('USART1')
        elif 'usart2' in query_lower:
            requirements['protocols'].append('USART2')
        else:
            requirements['protocols'].append('UART')  # Generic UART maps to USART1 functions
    if 'i2c' in query_lower or 'i2c1' in query_lower:
        requirements['protocols'].append('I2C1')
    
    return requirements


def calculate_required_pins(requirements):
    """Calculate exactly how many pins we need based on requirements."""
    total = 0
    
    # Explicit pins are always included
    total += len(requirements['explicit_pins'])
    
    # Protocols have fixed requirements
    protocol_pins = {
        'SPI1': 4,
        'UART': 2,
        'USART1': 2,
        'USART2': 2,
        'I2C1': 2
    }
    
    for protocol in requirements['protocols']:
        total += protocol_pins.get(protocol, 0)
    
    # Add all component requirements
    # The matching logic will handle deduplication if explicit pins cover these
    total += len(requirements['leds'])
    total += len(requirements['buttons'])
    total += len(requirements['adc_channels'])
    
    # Cap at reasonable limits
    return max(1, min(total, 8))


def match_explicit_requirements(db, requirements, all_pins):
    """Find pins that match explicit requirements first."""
    matched_pins = []
    used_pins = set()
    
    # 1. Match explicitly requested pins (HIGHEST PRIORITY)
    for explicit_pin in requirements['explicit_pins']:
        for doc, score, pin, category, functions in all_pins:
            pin_match = (pin.upper() == explicit_pin.upper())
            alias_match = explicit_pin.upper() in [a.strip().upper() for a in doc.metadata.get('aliases', '').split(',') if a.strip()]
            
            if pin_match or alias_match:
                if pin not in used_pins:
                    matched_pins.append((doc, -100.0, pin, category, functions))  # Very high priority score
                    used_pins.add(pin)
                    break
        else:
            print(f"WARNING: Could not find explicitly requested pin: {explicit_pin}")
    
    # 2. Match protocol requirements - FIXED UART MAPPING
    protocol_functions = {
        'SPI1': ['SPI1_SCK', 'SPI1_MISO', 'SPI1_MOSI', 'SPI1_NSS'],
        'USART1': ['USART1_TX', 'USART1_RX'],
        'USART2': ['USART2_TX', 'USART2_RX'],
        'UART': ['USART1_TX', 'USART1_RX'],  # ADDED: Generic UART maps to USART1
        'I2C1': ['I2C1_SCL', 'I2C1_SDA']
    }
    
    for protocol in requirements['protocols']:
        needed_functions = protocol_functions.get(protocol, [])
        print(f"DEBUG - Looking for protocol {protocol} functions: {needed_functions}")
        
        for func in needed_functions:
            func_found = False
            for doc, score, pin, category, functions in all_pins:
                if func.lower() in functions.lower() and pin not in used_pins:
                    matched_pins.append((doc, -50.0, pin, category, functions))
                    used_pins.add(pin)
                    func_found = True
                    print(f"DEBUG - Found {protocol} pin: {pin} for {func}")
                    break
            
            if not func_found:
                print(f"WARNING: Could not find pin for {protocol} function: {func}")
    
    # 3. Match LED requirements - IMPROVED MATCHING
    for led_req in requirements['leds']:
        led_found = False
        for doc, score, pin, category, functions in all_pins:
            aliases = [a.strip().upper() for a in doc.metadata.get('aliases', '').split(',') if a.strip()]
            
            # Improved matching: handle both "LED0" and numeric indices
            led_match = (category == 'led' and 
                        (led_req.upper() in aliases or
                         (led_req.upper().startswith('LED') and 
                          (led_req.upper() == f"LED{pin[-1]}" or  # LED0 == PB0
                           led_req.upper()[3:] == pin[-1]))) and  # "LED1" matches pin ending with "1"
                        pin not in used_pins)
            
            if led_match:
                matched_pins.append((doc, -10.0, pin, category, functions))
                used_pins.add(pin)
                led_found = True
                print(f"DEBUG - Found LED pin: {pin} for requirement {led_req}")
                break
        
        if not led_found and led_req:
            print(f"WARNING: Could not find LED for requirement: {led_req}")
    
    # 4. Match button requirements - IMPROVED MATCHING
    for btn_req in requirements['buttons']:
        btn_found = False
        for doc, score, pin, category, functions in all_pins:
            aliases = [a.strip().upper() for a in doc.metadata.get('aliases', '').split(',') if a.strip()]
            
            # Improved button matching
            btn_match = (category == 'button' and
                        (btn_req.upper() in aliases or
                         (btn_req.upper().startswith('SW') and 
                          (btn_req.upper() == f"SW{pin[-1]}" or  # SW0 == PA0
                           btn_req.upper()[2:] == pin[-1]))) and  # "SW1" matches pin ending with "1"
                        pin not in used_pins)
            
            if btn_match:
                matched_pins.append((doc, -10.0, pin, category, functions))
                used_pins.add(pin)
                btn_found = True
                print(f"DEBUG - Found button pin: {pin} for requirement {btn_req}")
                break
        
        if not btn_found and btn_req:
            print(f"WARNING: Could not find button for requirement: {btn_req}")
    
    # 5. Match ADC requirements
    for adc_req in requirements['adc_channels']:
        adc_found = False
        channel_num = adc_req.split('_CH')[-1] if '_CH' in adc_req else adc_req
        
        for doc, score, pin, category, functions in all_pins:
            adc_match = (f"ADC_IN{channel_num}" in functions.upper() and 
                        pin not in used_pins)
            
            if adc_match:
                matched_pins.append((doc, -10.0, pin, category, functions))
                used_pins.add(pin)
                adc_found = True
                print(f"DEBUG - Found ADC pin: {pin} for requirement {adc_req}")
                break
        
        if not adc_found and adc_req:
            print(f"WARNING: Could not find ADC for requirement: {adc_req}")
    
    return matched_pins, used_pins


def robust_pin_selection(db, user_query, all_scored_pins):
    """Completely redesigned pin selection that actually works."""
    # Parse what user actually wants
    requirements = parse_component_requirements(user_query)
    required_pins = calculate_required_pins(requirements)
    
    print(f"DEBUG - Requirements: {requirements}")
    print(f"DEBUG - Required pins: {required_pins}")
    
    # Phase 1: Match explicit requirements
    matched_pins, used_pins = match_explicit_requirements(db, requirements, all_scored_pins)
    
    print(f"DEBUG - Matched {len(matched_pins)} pins from explicit requirements")
    
    # Phase 2: If we still need more pins, fill from best matches
    if len(matched_pins) < required_pins:
        remaining_needed = required_pins - len(matched_pins)
        
        # Sort original pins by score (excluding already used ones)
        available_pins = [p for p in all_scored_pins if p[2] not in used_pins]
        available_pins.sort(key=lambda x: x[1])  # Lower score is better
        
        # Take best remaining pins
        for pin_data in available_pins[:remaining_needed]:
            matched_pins.append(pin_data)
            used_pins.add(pin_data[2])
    
    # Convert to final format
    final_pins = [doc for doc, score, pin, category, functions in matched_pins[:required_pins]]
    
    print(f"DEBUG - Final pin selection: {[p.metadata.get('pin') for p in final_pins]}")
    
    return final_pins, requirements, required_pins


def extract_search_keywords(query):
    """Enhanced keyword extraction with numeric quantity detection."""
    query_lower = query.lower()
    keywords = set()

    # Extract LED numbers
    led_matches = re.findall(r'led\s*(\d+)', query_lower)
    for led_num in led_matches:
        keywords.add(f"LED{led_num}")
    
    # Extract button/switch numbers
    sw_matches = re.findall(r'sw\s*(\d+)', query_lower)
    for sw_num in sw_matches:
        keywords.add(f"SW{sw_num}")
    
    # Extract multiple pins
    pin_matches = re.findall(r'p([a-z])(\d+)', query_lower)
    for port, num in pin_matches:
        pin_name = f"P{port.upper()}{num}"
        keywords.add(pin_name)
        keywords.add(f"port{port}")
        keywords.add(f"pin{num}")

    # Extract ADC channels
    adc_matches = re.findall(r'adc\s*channel\s*(\d+)', query_lower)
    for ch in adc_matches:
        keywords.add(f"ADC_CH{ch}")

    # Component type detection with numeric quantities
    number_words = {'two': 2, 'three': 3, 'four': 4, 'multiple': 3, 'both': 2, 'all': 4}
    component_keywords = {
        'button': 'button',
        'sw': 'button', 
        'switch': 'button',
        'led': 'led',
        'light': 'led',
        'adc': 'adc',
        'dac': 'dac',
        'uart': 'uart',
        'usart': 'uart',
        'spi': 'spi',
        'i2c': 'i2c'
    }
    
    # Detect component types and quantities
    for word, component in component_keywords.items():
        if word in query_lower:
            keywords.add(component)
            
            # Check for numeric quantities
            for quant_word, quant_num in number_words.items():
                if f"{quant_word} {word}" in query_lower or f"{word} {quant_word}" in query_lower:
                    keywords.add(f"multiple_{component}")
                    for i in range(quant_num):
                        keywords.add(f"{component}{i+1}")

    # Peripherals
    peripherals = ['adc', 'dac', 'gpio', 'uart', 'usart', 'spi', 'i2c', 'timer', 'tim', 'dma', 'pwm']
    for periph in peripherals:
        if periph in query_lower:
            keywords.add(periph)

    # Operations
    operations = ['read', 'write', 'toggle', 'init', 'setup', 'configure', 'interrupt', 'polling', 'dma', 'transmit', 'receive', 'tx', 'rx']
    for op in operations:
        if op in query_lower:
            keywords.add(op)

    # Protocol-specific keywords
    if any(word in query_lower for word in ['configure', 'setup', 'initialize']):
        keywords.add('configuration')
        if 'uart' in query_lower or 'usart' in query_lower:
            keywords.update(['tx', 'rx', 'usart1', 'usart2'])
        if 'spi' in query_lower:
            keywords.update(['sck', 'miso', 'mosi', 'nss', 'spi1'])
        if 'i2c' in query_lower:
            keywords.update(['scl', 'sda', 'i2c1'])

    # Multi-pin indicators with better quantity detection
    if any(word in query_lower for word in ['multiple', 'several', 'both', 'all', 'each', 'every']):
        keywords.add('multiple_pins')
    if any(quant in query_lower for quant in ['two', 'three', 'four']):
        keywords.add('multiple_pins')
        
    if 'channel' in query_lower and 'adc' in query_lower:
        keywords.add('multiple_adc')
    if 'interrupt' in query_lower and ('multiple' in query_lower or 'each' in query_lower):
        keywords.add('multiple_interrupts')

    # Context-based keywords
    if any(k in query_lower for k in ['turn on', 'set', 'high', 'activate']):
        keywords.update(['output', 'write'])
    if any(k in query_lower for k in ['turn off', 'clear', 'low', 'deactivate']):
        keywords.update(['output', 'write'])
    if any(k in query_lower for k in ['read', 'get', 'measure', 'sense']):
        keywords.update(['input', 'read'])
    if 'every' in query_lower or 'ms' in query_lower or 'periodic' in query_lower:
        keywords.update(['timer', 'periodic'])

    return list(keywords)


def score_individual_pins(results, keywords, query_flags):
    """Enhanced scoring with better multi-component prioritization."""
    scored = []
    
    # Extract query flags
    query_lower = query_flags['query_lower']
    has_adc = query_flags['has_adc']
    has_led = query_flags['has_led']
    has_button = query_flags['has_button']
    has_uart = query_flags['has_uart']
    has_spi = query_flags['has_spi']
    has_i2c = query_flags['has_i2c']
    
    for doc, base_score in results:
        pin = doc.metadata.get('pin', '').upper()
        aliases_str = doc.metadata.get('aliases', '')
        aliases = [a.strip().upper() for a in aliases_str.split(',') if a.strip()]
        category = doc.metadata.get('category', '').lower()
        functions = doc.metadata.get('functions', '').lower()
        
        score = base_score
        
        # CRITICAL: Exact pin or alias match (highest priority)
        for kw in keywords:
            if kw.upper() == pin:
                score -= 2.0
            if kw.upper() in aliases:
                score -= 2.5

        # Function matching boosts
        if 'adc' in keywords and 'adc' in functions:
            score -= 0.8
        if any(p in keywords for p in ['uart', 'usart', 'serial']) and any(u in functions for u in ['uart', 'usart']):
            score -= 0.8
        if 'spi' in keywords and 'spi' in functions:
            score -= 0.8
        if 'i2c' in keywords and 'i2c' in functions:
            score -= 0.8
        if any(k in keywords for k in ['input', 'read', 'button']) and 'gpio_input' in functions:
            score -= 0.5
        if any(k in keywords for k in ['output', 'write', 'led']) and 'gpio_output' in functions:
            score -= 0.5
        
        scored.append((doc, score, pin, category, functions))
    
    # Sort by score (lower is better)
    scored.sort(key=lambda x: x[1])
    return scored


def smart_retrieve_with_tags(db, user_query, k_pins=3, k_code=2):
    """REDESIGNED: Robust retrieval that actually handles multi-pin correctly."""
    keywords = extract_search_keywords(user_query)
    enhanced_query = user_query + " " + " ".join(keywords)
    
    # Get ALL available pins for comprehensive matching
    search_k = 80  # Get plenty of candidates
    all_results = db.similarity_search_with_score(enhanced_query, k=search_k)
    
    pin_results = [r for r in all_results if r[0].metadata.get('doc_type') == 'pin_individual']
    group_results = [r for r in all_results if r[0].metadata.get('doc_type') == 'pin_grouped']
    code_results = [r for r in all_results if r[0].metadata.get('doc_type') == 'code_example']

    # Score individual pins
    scored_pin_results = score_individual_pins(pin_results, keywords, {
        'query_lower': user_query.lower(),
        'has_adc': 'adc' in user_query.lower(),
        'has_led': 'led' in user_query.lower(), 
        'has_button': any(word in user_query.lower() for word in ['button', 'sw', 'switch']),
        'has_uart': any(proto in user_query.lower() for proto in ['uart', 'usart']),
        'has_spi': 'spi' in user_query.lower(),
        'has_i2c': 'i2c' in user_query.lower(),
        'is_config_query': any(word in user_query.lower() for word in ['configure', 'setup', 'initialize', 'init']),
        'requires_adc_led': False,
        'requires_button_led': False,
    })
    
    # USE NEW ROBUST SELECTION
    top_pins, requirements, required_pins = robust_pin_selection(db, user_query, scored_pin_results)
    
    # Rest of code for groups and code examples
    top_groups = [r[0] for r in group_results[:3]]
    
    # Simple code scoring for now
    def score_code(results):
        scored = []
        for doc, base_score in results:
            score = base_score
            # Simple matching based on peripherals in metadata
            peripherals = doc.metadata.get('peripherals', '').lower()
            if any(p in user_query.lower() for p in ['adc', 'analog']) and 'adc' in peripherals:
                score -= 1.0
            if any(p in user_query.lower() for p in ['spi']) and 'spi' in peripherals:
                score -= 1.0
            if any(p in user_query.lower() for p in ['uart', 'usart']) and 'uart' in peripherals:
                score -= 1.0
            if any(p in user_query.lower() for p in ['i2c']) and 'i2c' in peripherals:
                score -= 1.0
            scored.append((doc, score))
        
        scored.sort(key=lambda x: x[1])
        return [doc for doc, _ in scored[:k_code]]
    
    top_code = score_code(code_results)
    
    return {'pins': top_pins, 'groups': top_groups, 'code': top_code}, keywords, required_pins


def format_results(results, required_pins=1):
    """Format results with multi-pin support."""
    output = []
    
    if results['groups']:
        output.append("AVAILABLE PINS BY FUNCTION:")
        for doc in results['groups'][:2]:
            peripheral = doc.metadata.get('peripheral', 'N/A')
            pins_str = doc.metadata.get('pins', '')
            pins = [p.strip() for p in pins_str.split(',') if p.strip()]
            output.append(f"  • {peripheral} ({len(pins)} pins): {', '.join(pins[:5])}{'...' if len(pins) > 5 else ''}")
        output.append("")
    
    if results['pins']:
        if required_pins > 1:
            output.append(f"RECOMMENDED PINS ({required_pins} required):")
            for i, doc in enumerate(results['pins'][:required_pins], 1):
                pin = doc.metadata.get('pin', 'N/A')
                aliases = doc.metadata.get('aliases', '').replace(',', ', ').strip()
                category = doc.metadata.get('category', 'general')
                functions = doc.metadata.get('functions', 'N/A')
                
                alias_str = f" ({aliases})" if aliases else ""
                output.append(f"  {i}. {pin}{alias_str} [{category}]")
                output.append(f"     Functions: {functions}")
                
                if i < len(results['pins'][:required_pins]):
                    output.append("")
        else:
            top = results['pins'][0]
            pin = top.metadata.get('pin', 'N/A')
            aliases = top.metadata.get('aliases', '').replace(',', ', ').strip()
            category = top.metadata.get('category', 'general')
            functions = top.metadata.get('functions', 'N/A')
            
            output.append("RECOMMENDED PIN:")
            alias_str = f" ({aliases})" if aliases else ""
            output.append(f"  ✓ {pin}{alias_str} [{category}]")
            output.append(f"    Functions: {functions}")
            
            if len(results['pins']) > 1:
                output.append("\n  Alternates:")
                for doc in results['pins'][1:3]:
                    p = doc.metadata.get('pin')
                    a = doc.metadata.get('aliases', '').replace(',', ', ').strip()
                    a_str = f" ({a})" if a else ""
                    output.append(f"    • {p}{a_str}")
        output.append("")
    
    if results['code']:
        output.append("RELEVANT CODE EXAMPLES:")
        for i, doc in enumerate(results['code'], 1):
            filename = doc.metadata.get('filename', 'Unknown')
            peripherals = doc.metadata.get('peripherals', '')
            operations = doc.metadata.get('operations', '')
            
            output.append(f"\n{i}. {filename}")
            if peripherals:
                output.append(f"   Peripherals: {peripherals}")
            if operations:
                output.append(f"   Operations: {operations}")
        output.append("")
    
    return "\n".join(output)


def augment_prompt(user_query, k_pins=3, k_code=2, verbose=False):
    """Generate enhanced prompt with multi-pin support."""
    db = Chroma(persist_directory=PERSIST_DIR, embedding_function=embeddings)
    
    results, keywords, required_pins = smart_retrieve_with_tags(db, user_query, k_pins=k_pins, k_code=k_code)
    
    if verbose:
        print(f"\nQuery: '{user_query}'")
        print(f"Keywords: {keywords}")
        print(f"Required pins: {required_pins}")
        print(f"Retrieved: {len(results['pins'])} pin(s), {len(results['groups'])} group(s), {len(results['code'])} example(s)\n")
    
    context = format_results(results, required_pins)
    
    prompt = f"""USER REQUEST: {user_query}

You are an expert STM32F051C6TX embedded systems programmer using HAL drivers.
Generate complete, production-ready embedded C code based on the context below.

{context}

CRITICAL INSTRUCTIONS:
1. Target MCU: STM32F051C6TX with HAL library
2. Use the HAL library
3. Use ONLY the pins listed above that match the required function
4. Follow the code patterns from the examples
5. Place new code within USER CODE sections:
   /* USER CODE BEGIN ... */
   /* USER CODE END ... */
6. Include all necessary #includes, #defines, and declarations
7. Write complete, compilable code - not pseudocode
8. Add clear comments explaining pin choices
9. For multi-pin setups, ensure proper configuration of all required pins

Return your response in this format:

[C_CODE]
<complete C code>
[/C_CODE]

[PIN_EXPLANATION]
<list each pin, its function, and purpose>
[/PIN_EXPLANATION]

[CONFIGURATION_NOTES]
<setup notes, clock configs, peripheral initializations>
[/CONFIGURATION_NOTES]
"""
    
    return prompt


def test_retrieval(query):
    """Enhanced test function with detailed debugging."""
    print("=" * 60)
    print(f"TEST: {query}")
    print("=" * 60)
    
    try:
        # Test the requirements parsing separately
        requirements = parse_component_requirements(query)
        required_pins = calculate_required_pins(requirements)
        print(f"PARSED REQUIREMENTS: {requirements}")
        print(f"CALCULATED PINS NEEDED: {required_pins}")
        
        enhanced = augment_prompt(query, k_pins=8, k_code=2, verbose=True)
        
        print("\n" + "=" * 60)
        print("ENHANCED PROMPT:")
        print("=" * 60)
        print(enhanced)
        print("\n")
    except Exception as e:
        print(f"ERROR: {e}")
        import traceback
        traceback.print_exc()


"""if __name__ == "__main__":
    print("\nTESTING ROBUST MULTI-PIN RETRIEVAL")
    print("=" * 60)
    
    test_queries = [
        "Configure UART for serial communication",
        "Read data from I2C sensor",
        "Control LED and read button",
        "Setup ADC on PA0 and LED on PA0",
        "Turn on LEDs on PA5, PB0, PB1, and PB2",
        "Binary counter with 4 LEDs, 2 buttons",
        "Configure ADC to read voltage",
        "Control 3 LEDs"
    ]
    
    for query in test_queries:
        test_retrieval(query)
        input("\nPress Enter for next test...")"""

if __name__ == "__main__":
    print("\nTESTING ROBUST MULTI-PIN RETRIEVAL")
    print("=" * 60)
    
    test_queries = [
        "Configure PA5 as output and read button on PA0"
    ]

    for query in test_queries:
        print(f"\nRunning test: {query}")
        start_time = time.perf_counter()   # start the timer

        test_retrieval(query)

        end_time = time.perf_counter()     # end the timer
        elapsed = end_time - start_time
        print(f"Time taken: {elapsed:.3f} seconds")

        input("\nPress Enter for next test...")
