import os
import re
import requests  # Add this import
#from langchain_community.vectorstores import Chroma
from langchain_chroma import Chroma


PERSIST_DIR = "./chroma_db"

# ============================================================
# JINA EMBEDDINGS (API-BASED) - CORRECTED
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


def extract_search_keywords(query):
    """Extract specific keywords from user query for tag matching."""
    query_lower = query.lower()
    keywords = set()

    if 'led' in query_lower:
        keywords.add('led')
        led_match = re.search(r'led\s*(\d+)', query_lower)
        if led_match:
            keywords.add(f"LED{led_match.group(1)}")

    pin_match = re.search(r'p([a-z])(\d+)', query_lower)
    if pin_match:
        port, num = pin_match.groups()
        pin_name = f"P{port.upper()}{num}"
        keywords.add(pin_name)
        keywords.add(f"port{port}")
        keywords.add(f"pin{num}")

    peripherals = ['adc', 'dac', 'gpio', 'uart', 'usart', 'spi', 'i2c', 'timer', 'tim', 'dma', 'pwm']
    for periph in peripherals:
        if periph in query_lower:
            keywords.add(periph)

    operations = ['read', 'write', 'toggle', 'init', 'setup', 'interrupt', 'polling', 'dma', 'transmit', 'receive', 'tx', 'rx']
    for op in operations:
        if op in query_lower:
            keywords.add(op)

    if any(k in query_lower for k in ['turn on', 'set', 'high', 'activate']):
        keywords.update(['output', 'write'])
    if any(k in query_lower for k in ['turn off', 'clear', 'low', 'deactivate']):
        keywords.update(['output', 'write'])
    if any(k in query_lower for k in ['read', 'get', 'measure', 'sense']):
        keywords.update(['input', 'read'])
    if 'every' in query_lower or 'ms' in query_lower or 'periodic' in query_lower:
        keywords.update(['timer', 'periodic'])

    return list(keywords)


def smart_retrieve_with_tags(db, user_query, k_pins=3, k_code=2):
    """Enhanced retrieval with fixed scoring."""
    keywords = extract_search_keywords(user_query)
    enhanced_query = user_query + " " + " ".join(keywords)
    
    # Get more candidates for scoring
    all_results = db.similarity_search_with_score(enhanced_query, k=20)
    
    pin_results = [r for r in all_results if r[0].metadata.get('doc_type') == 'pin_individual']
    group_results = [r for r in all_results if r[0].metadata.get('doc_type') == 'pin_grouped']
    code_results = [r for r in all_results if r[0].metadata.get('doc_type') == 'code_example']
    
    # Score pins
    def score_pins(results):
        scored = []
        for doc, base_score in results:
            pin = doc.metadata.get('pin', '').upper()
            aliases_str = doc.metadata.get('aliases', '')
            aliases = [a.strip().upper() for a in aliases_str.split(',') if a.strip()]
            category = doc.metadata.get('category', '').lower()
            
            score = base_score
            
            # CRITICAL: Exact pin match
            for kw in keywords:
                if kw.upper() == pin:
                    score -= 1.0  # Massive boost
            
            # CRITICAL: Exact alias match (LED0, LED2, SW0, etc.)
            for kw in keywords:
                if kw.upper() in aliases:
                    score -= 2.0  # HUGE boost for alias match
            
            # Penalty for wrong category
            if 'led' in [k.lower() for k in keywords] and category != 'led':
                score += 0.3
            if 'button' in [k.lower() for k in keywords] and category != 'button':
                score += 0.3
            
            scored.append((doc, score))
        
        scored.sort(key=lambda x: x[1])
        return [doc for doc, _ in scored[:k_pins]]
    
    # Score code
    def score_code(results):
        scored = []
        
        # Query analysis
        has_led = 'led' in [k.lower() for k in keywords]
        has_timer = 'timer' in [k.lower() for k in keywords] or 'tim' in [k.lower() for k in keywords]
        has_toggle = 'toggle' in [k.lower() for k in keywords]
        has_adc = 'adc' in [k.lower() for k in keywords]
        has_spi = 'spi' in [k.lower() for k in keywords]
        has_uart = 'uart' in [k.lower() for k in keywords]
        has_write = 'write' in [k.lower() for k in keywords] or 'output' in [k.lower() for k in keywords]
        
        for doc, base_score in results:
            filename = doc.metadata.get('filename', '').lower()
            peripherals = doc.metadata.get('peripherals', '').lower()
            operations = doc.metadata.get('operations', '').lower()
            
            score = base_score
            
            # BOOST 1: Simple GPIO write for "turn on LED"
            if has_led and has_write and not has_timer and not has_toggle:
                if 'gpio' in filename and 'writepin' in filename:
                    score -= 1.5  # Top priority
                elif 'gpio' in filename and 'output' in filename:
                    score -= 1.0
            
            # BOOST 2: Timer + LED toggle
            if has_led and has_timer and has_toggle:
                if 'timer' in filename and ('led' in filename or 'toggle' in filename):
                    score -= 2.0  # Highest priority
                elif 'timer' in peripherals and 'gpio' in peripherals:
                    score -= 1.0
            
            # BOOST 3: ADC queries
            if has_adc:
                if 'adc' in filename and 'single' in filename:
                    score -= 1.0
                elif 'adc' in peripherals:
                    score -= 0.5
            
            # BOOST 4: SPI queries
            if has_spi:
                if 'spi' in filename and 'master' in filename:
                    score -= 1.0
            
            # PENALTY 1: Wrong peripheral for simple queries
            if has_led and not has_adc and not has_spi and not has_uart:
                if any(p in peripherals for p in ['adc', 'spi', 'uart', 'i2c', 'dac']):
                    score += 1.0  # Big penalty
            
            # PENALTY 2: Complex files for simple queries
            if 'multichannel' in filename and not has_adc:
                score += 0.5
            
            scored.append((doc, score))
        
        scored.sort(key=lambda x: x[1])
        return [doc for doc, _ in scored[:k_code]]
    
    top_pins = score_pins(pin_results)
    top_groups = [r[0] for r in group_results[:3]]
    top_code = score_code(code_results)
    
    return {'pins': top_pins, 'groups': top_groups, 'code': top_code}, keywords


def format_results(results):
    """Format results cleanly."""
    output = []
    
    # Pin groups
    if results['groups']:
        output.append("AVAILABLE PINS BY FUNCTION:")
        for doc in results['groups'][:2]:
            peripheral = doc.metadata.get('peripheral', 'N/A')
            pins_str = doc.metadata.get('pins', '')
            pins = [p.strip() for p in pins_str.split(',') if p.strip()]
            output.append(f"  • {peripheral} ({len(pins)} pins): {', '.join(pins[:5])}{'...' if len(pins) > 5 else ''}")
        output.append("")
    
    # Individual pins
    if results['pins']:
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
    
    # Code examples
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
            
            """# Show code preview
            content = doc.page_content.split('//--START--')[0][:400]
            output.append(f"\n{content}...\n")
            output.append("-" * 60)"""
        output.append("")
    
    return "\n".join(output)


def augment_prompt(user_query, k_pins=3, k_code=2, verbose=False):
    """Generate enhanced prompt."""
    db = Chroma(persist_directory=PERSIST_DIR, embedding_function=embeddings)
    
    results, keywords = smart_retrieve_with_tags(db, user_query, k_pins=k_pins, k_code=k_code)
    
    if verbose:
        print(f"\nQuery: '{user_query}'")
        print(f"Keywords: {keywords}")
        print(f"Retrieved: {len(results['pins'])} pin(s), {len(results['groups'])} group(s), {len(results['code'])} example(s)\n")
    
    context = format_results(results)
    
    prompt = f"""USER REQUEST: {user_query}

You are an expert STM32F051C6TX embedded systems programmer using HAL drivers.
Generate complete, production-ready embedded C code based on the context below.

{context}

CRITICAL INSTRUCTIONS:
1. Target MCU: STM32F051C6TX with HAL library
2. Use ONLY the pins listed above that match the required function
3. Follow the code patterns from the examples
4. Place new code within USER CODE sections:
   /* USER CODE BEGIN ... */
   /* USER CODE END ... */
5. Include all necessary #includes, #defines, and declarations
6. Write complete, compilable code - not pseudocode
7. Add clear comments explaining pin choices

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
    """Test function."""
    print("=" * 60)
    print(f"TEST: {query}")
    print("=" * 60)
    
    try:
        enhanced = augment_prompt(query, k_pins=3, k_code=2, verbose=True)
        
        print("\n" + "=" * 60)
        print("ENHANCED PROMPT:")
        print("=" * 60)
        print(enhanced)
        print("\n")
    except Exception as e:
        print(f"ERROR: {e}")
        import traceback
        traceback.print_exc()


if __name__ == "__main__":
    print("\nTESTING RETRIEVAL")
    print("=" * 60)
    
    test_queries = [
        # Minimal
        "Use timer",
        "Periodic interrupt",
        "Delay with timer",
        
        # Moderate
        "Toggle LED every 500ms",
        "Blink LED with timer",
        "Create 1 second periodic interrupt",
        
        # Detailed
        "Toggle LED2 every 500ms using TIM3 interrupt",
        "Configure TIM2 to generate an interrupt every 1 second and toggle LED0 in the callback",
        "Use timer in interrupt mode to blink LED at 2Hz frequency",
        "Set up a timer with prescaler and period to toggle an LED every 250ms",
    ]
    
    for query in test_queries:
        test_retrieval(query)
        input("\nPress Enter for next test...")