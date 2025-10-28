# ChatAI_MakeMySTMdo-some-prompt-AI-Assisted-STM32-Programming-Interface
# AI-Assisted STM32 Programming Interface

**ChatAI_MakeMySTMdo("some prompt"): Transform Natural Language into Embedded C Code**

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Python 3.8+](https://img.shields.io/badge/python-3.8+-blue.svg)](https://www.python.org/downloads/)
[![STM32](https://img.shields.io/badge/STM32-F051C6-blue.svg)](https://www.st.com/en/microcontrollers-microprocessors/stm32f051c6.html)

## 📋 Table of Contents
- [Project Overview](#project-overview)
- [Key Features](#key-features)
- [System Architecture](#system-architecture)
- [How It Works](#how-it-works)
- [Prerequisites](#prerequisites)
- [Installation](#installation)
  - [WSL/Linux Setup](#wsllinux-setup)
  - [Windows Setup](#windows-setup)
- [Hardware Requirements](#hardware-requirements)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Performance Metrics](#performance-metrics)
- [Limitations](#limitations)
- [Contributing](#contributing)
- [License](#license)
- [Acknowledgments](#acknowledgments)

---

## 🎯 Project Overview

This project addresses a critical barrier in embedded systems development: **the steep learning curve for STM32 microcontroller programming**. Researchers, students, and engineers often spend hours consulting datasheets, debugging peripheral initialization sequences, and resolving compilation errors—time that could be better spent on their primary research objectives.

**Solution:** An AI-powered interface that transforms natural language descriptions into compilable, hardware-ready embedded C code for the STM32F051C6 microcontroller.

### Problem Statement
STM32 microcontrollers require deep knowledge of:
- Pin configurations and alternate functions
- HAL (Hardware Abstraction Layer) library conventions
- Peripheral initialization sequences (UART, I2C, ADC, Timers, etc.)
- Clock configuration and protocol-specific naming conventions

These domain-specific requirements create substantial friction for novice developers and non-embedded researchers.

### Research Achievements
- **100% compilation success rate** across test cases
- **89% hardware integration success** with physical validation
- **Outperformed baseline AI models** (60% first-attempt compilation → 100% with context enhancement)
- **Modular architecture** supporting easy extension to other STM32 families

---

## ✨ Key Features

### 🤖 AI-Powered Code Generation
- Integrates **Claude-3.5-Sonnet** for natural language to C code translation
- Context-aware prompt engineering with hardware constraint validation
- Automatic error detection and iterative correction

### 🔧 Context Enhancement Engine
- **Vector database (ChromaDB)** storing STM32F051C6 specifications
- **Hardware constraint validation** (pin availability, peripheral conflicts)
- **Retrieval-Augmented Generation (RAG)** with reusable code examples
- Prevents common errors: pin conflicts, missing clock enables, protocol mismatches

### 🛠️ Automated Toolchain Integration
- **GCC ARM toolchain** for compilation
- **Make-based build system** for reproducible builds
- **ST-Link flashing** directly to hardware
- Automatic error parsing and recovery loops

### 💻 User-Friendly Interface
- **PyQt6 desktop application** with conversational chat interface
- Real-time build logs and code editor
- Project management with saved conversations
- Syntax highlighting and error reporting

---

## 🏗️ System Architecture

The system consists of four modular subsystems:

```
┌─────────────────────────────────────────────────────────────────┐
│                     User Interface (PyQt6)                       │
│  • Chat Interface  • Code Editor  • Build Log  • Project Mgmt   │
└────────────────────────┬────────────────────────────────────────┘
                         │
        ┌────────────────┴────────────────┐
        │                                  │
┌───────▼──────────┐           ┌──────────▼─────────┐
│   Context Engine │           │   API Framework    │
│  • RAG Retrieval │◄─────────►│  • Claude API      │
│  • Pin Validator │           │  • Parser          │
│  • Code Examples │           │  • Formatter       │
└──────────────────┘           └──────────┬─────────┘
                                          │
                               ┌──────────▼─────────┐
                               │  Toolchain         │
                               │  • GCC Compiler    │
                               │  • Make Builder    │
                               │  • ST-Link Flash   │
                               └──────────┬─────────┘
                                          │
                               ┌──────────▼─────────┐
                               │  STM32F051C6 MCU   │
                               └────────────────────┘
```

### Subsystem Details

1. **Context Enhancement Engine**
   - Parses user requirements from natural language
   - Queries vector database for relevant pin configurations
   - Validates hardware constraints (e.g., ADC pins, timer channels)
   - Assembles enhanced prompts with domain-specific context

2. **API Framework**
   - Interfaces with Claude-3.5-Sonnet via Anthropic API
   - Extracts structured output (C code, pin explanations, configuration notes)
   - Handles markdown formatting and code fence removal

3. **Toolchain Integration**
   - Writes AI-generated code to `Core/Src/main.c`
   - Executes Make-based compilation with ARM GCC
   - Parses compiler errors and feeds back to AI for correction
   - Flashes binary to STM32 via st-flash utility

4. **User Interface**
   - Threaded execution to prevent UI freezing during compilation
   - Project-based conversation management
   - Real-time status updates and build logs

---

## ⚙️ How It Works

### Workflow Overview

1. **User Input:** Type a natural language prompt (e.g., "Blink LED on PA5 at 1Hz")

2. **Context Enhancement:**
   - System parses requirements (LED → GPIO output needed)
   - Queries vector database for PA5 specifications
   - Validates that PA5 supports GPIO_OUTPUT function
   - Retrieves similar code examples from database

3. **AI Code Generation:**
   - Enhanced prompt sent to Claude-3.5-Sonnet
   - AI generates complete C code with HAL initialization
   - Output structured into three sections:
     - C Code (compilable implementation)
     - Pin Explanations (hardware mappings)
     - Configuration Notes (clock setup, usage tips)

4. **Automated Build & Flash:**
   - Code written to `main.c`
   - `make` command compiles project
   - If errors occur: parse error → send back to AI → regenerate
   - On success: `make flash` programs the STM32 board
   - Hardware validated via oscilloscope/logic analyzer

### Example Interaction

```
User: "Generate 1kHz PWM on PA6 for LED brightness control"

System: [Context Enhancement]
- Identifies PA6 supports TIM3_CH1 (Timer 3, Channel 1)
- Validates timer availability
- Retrieves PWM example from database

AI Output:
✓ Configures TIM3 at 8MHz with prescaler for 1kHz
✓ Sets PA6 as alternate function (AF1)
✓ Initializes PWM with 50% duty cycle
✓ Enables GPIOA and TIM3 clocks

Result: 100% compilation success, 1.02kHz measured on oscilloscope
```

---

## 📦 Prerequisites

### Hardware
- **STM32F051C6 Development Board** (or compatible STM32F0 series)
- **ST-Link V2 Programmer** (usually integrated on dev boards)
- **USB Cable** for programming and power
- **(Optional)** Oscilloscope, logic analyzer, or multimeter for signal validation

### Software Dependencies

#### Core Requirements
- **Python 3.8+**
- **ARM GCC Toolchain** (arm-none-eabi-gcc)
- **Make** (GNU Make 4.0+)
- **ST-Link Tools** (st-flash, st-info)
- **Git** (for cloning repository)

#### Python Libraries
- `PyQt6` - GUI framework
- `anthropic` - Claude API client
- `chromadb` - Vector database
- `sentence-transformers` - Embeddings generation
- `requests` - HTTP client
- Additional dependencies in `requirements.txt`

---

## 🚀 Installation

### WSL/Linux Setup

#### 1. Install System Packages

**Ubuntu/Debian:**
```bash
# Update package lists
sudo apt update && sudo apt upgrade -y

# Install ARM GCC toolchain
sudo apt install gcc-arm-none-eabi binutils-arm-none-eabi -y

# Install build tools
sudo apt install make build-essential -y

# Install ST-Link tools
sudo apt install stlink-tools -y

# Install Python development headers
sudo apt install python3-pip python3-dev python3-venv -y

# Install USB access tools
sudo apt install libusb-1.0-0-dev -y
```

**Arch Linux:**
```bash
sudo pacman -S arm-none-eabi-gcc arm-none-eabi-binutils \
               arm-none-eabi-newlib make stlink python python-pip
```

#### 2. Configure USB Permissions (Linux)

```bash
# Add udev rules for ST-Link
sudo tee /etc/udev/rules.d/49-stlink.rules > /dev/null <<EOF
# ST-Link V2
SUBSYSTEMS=="usb", ATTRS{idVendor}=="0483", ATTRS{idProduct}=="3748", \
    MODE="0666", GROUP="plugdev"
# ST-Link V2-1
SUBSYSTEMS=="usb", ATTRS{idVendor}=="0483", ATTRS{idProduct}=="374b", \
    MODE="0666", GROUP="plugdev"
EOF

# Reload udev rules
sudo udevadm control --reload-rules
sudo udevadm trigger

# Add your user to plugdev group
sudo usermod -a -G plugdev $USER

# Log out and back in for group changes to take effect
```

#### 3. Clone Repository & Install Python Dependencies

```bash
# Clone the repository
git clone https://github.com/MaishaMagavha/ChatAI_MakeMySTMdo-some-prompt-AI-Assisted-STM32-Programming-Interface
cd ChatAI_MakeMySTMdo-some-prompt-AI-Assisted-STM32-Programming-Interface

# Create virtual environment
python3 -m venv venv
source venv/bin/activate

# Install Python packages
pip install --upgrade pip
pip install -r requirements.txt
```

#### 4. Set Up Anthropic API Key

```bash
# Create .env file
cat > .env << EOF
ANTHROPIC_API_KEY=your_api_key_here
EOF

# Alternatively, export as environment variable
export ANTHROPIC_API_KEY="your_api_key_here"
```

Get your API key from: [Anthropic Console](https://console.anthropic.com/)

#### 5. Verify Installation

```bash
# Check ARM toolchain
arm-none-eabi-gcc --version

# Check Make
make --version

# Check ST-Link (with board connected)
st-info --probe

# Test Python environment
python UI.py
```

---

### Windows Setup

#### 1. Install ARM GCC Toolchain

**Download and install:**
- [GNU Arm Embedded Toolchain](https://developer.arm.com/downloads/-/gnu-rm) (get the Windows installer)
- During installation, check "Add path to environment variable"

**Verify installation:**
```cmd
arm-none-eabi-gcc --version
```

#### 2. Install Make for Windows

**Option A: Using Chocolatey (Recommended)**
```cmd
# Install Chocolatey first (if not installed):
# Run PowerShell as Administrator, then:
Set-ExecutionPolicy Bypass -Scope Process -Force; [System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072; iex ((New-Object System.Net.WebClient).DownloadString('https://community.chocolatey.org/install.ps1'))

# Install Make
choco install make
```

**Option B: Using MinGW-w64**
```cmd
# Download from: https://www.mingw-w64.org/
# Add MinGW bin directory to PATH: C:\mingw64\bin
```

**Option C: Manual Installation**
- Download [GnuWin32 Make](https://gnuwin32.sourceforge.net/packages/make.htm)
- Add to PATH: `C:\Program Files (x86)\GnuWin32\bin`

#### 3. Install ST-Link Drivers and Tools

**ST-Link Driver:**
- Download from [ST-Link Driver](https://www.st.com/en/development-tools/stsw-link009.html)
- Install the USB driver

**ST-Link Utility (Command Line):**
```cmd
# Using Chocolatey
choco install stlink

# OR download from:
# https://github.com/stlink-org/stlink/releases
# Extract and add to PATH
```

#### 4. Install Python and Git

- [Python 3.8+](https://www.python.org/downloads/) - Check "Add Python to PATH"
- [Git for Windows](https://git-scm.com/download/win)

#### 5. Clone Repository & Install Dependencies

```cmd
# Open Command Prompt or PowerShell
git clone [https://github.com/MaishaMagavha/ChatAI_MakeMySTMdo-some-prompt-AI-Assisted-STM32-Programming-Interface]
cd ChatAI_MakeMySTMdo-some-prompt-AI-Assisted-STM32-Programming-Interface

# Create virtual environment
python -m venv venv
venv\Scripts\activate

# Install packages
pip install --upgrade pip
pip install -r requirements.txt
```

#### 6. Configure API Key

**Create `.env` file in project root:**
```
ANTHROPIC_API_KEY=your_api_key_here
```

#### 7. Verify Installation

```cmd
arm-none-eabi-gcc --version
make --version
st-info --probe
python UI.py
```

---

## 🔌 Hardware Requirements

### Minimum Setup
- **STM32F051C6 Development Board**
- **USB Cable** (for ST-Link connection)

### Recommended for Full Testing
- **Oscilloscope** - Signal validation (PWM, UART, etc.)
- **Logic Analyzer** - Protocol debugging (I2C, SPI)
- **Multimeter** - Voltage/current measurements
- **Breadboard & Jumper Wires** - External peripheral connections

### Pin Configuration (STM32F051C6)
The system supports:
- **36 GPIO pins** with various alternate functions
- **10 ADC channels** (PA0-PA7, PB0-PB1)
- **4 Timers** (TIM1, TIM2, TIM3, TIM14, TIM16, TIM17)
- **2 USART/UART** interfaces
- **2 I2C** interfaces
- **2 SPI** interfaces

---

## 📖 Usage

### Starting the Application

```bash
# Activate virtual environment (if not already active)
source venv/bin/activate  # Linux/WSL
# OR
venv\Scripts\activate     # Windows

# Launch GUI
python UI.py
```

### Creating Your First Project

1. **Create New Project**
   - Click "New Project" in the UI
   - Enter project name (e.g., "BlinkLED")

2. **Enter Natural Language Prompt**
   ```
   "Blink LED on PA5 every 500ms"
   ```

3. **Generate Code**
   - Click "Send" or press Enter
   - System enhances prompt with hardware context
   - AI generates C code automatically

4. **View Generated Code**
   - Switch to "Code" tab to see full implementation
   - Review pin explanations and configuration notes

5. **Build & Flash**
   - Code automatically compiles via Makefile
   - Check "Build Log" tab for compilation status
   - On success, binary flashes to connected STM32
   - Disconnect/reconnect USB to reset and run

### Example Prompts

**GPIO Control:**
```
"Toggle LED on PB1 when button on PA0 is pressed"
```

**ADC Reading:**
```
"Read analog voltage on PA1 (ADC channel 1) and print to UART"
```

**PWM Generation:**
```
"Generate 2kHz PWM on PA8 with 75% duty cycle"
```

**UART Communication:**
```
"Send 'Hello World' via UART1 on PA9/PA10 at 115200 baud"
```

**I2C Interfacing:**
```
"Read temperature from DS3231 RTC via I2C on PB6/PB7"
```

**Timer Interrupt:**
```
"Trigger interrupt every 1 second using TIM2"
```

### Iterative Refinement

If the first attempt has errors:
1. System automatically parses compiler errors
2. Sends error context back to AI
3. AI regenerates corrected code
4. Process repeats until successful (max 3 attempts)

---

## 📁 Project Structure

```
ai-stm32-interface/
│
├── Core/
│   ├── Inc/                      # Header files
│   │   ├── main.h
│   │   ├── stm32f0xx_hal_conf.h
│   │   └── stm32f0xx_it.h
│   ├── Src/                      # Source files
│   │   ├── main.c               # AI-generated code writes here
│   │   ├── stm32f0xx_hal_msp.c
│   │   ├── stm32f0xx_it.c
│   │   ├── syscalls.c
│   │   ├── sysmem.c
│   │   └── system_stm32f0xx.c
│   └── Startup/
│       └── startup_stm32f051c6tx.s
│
├── Drivers/
│   ├── CMSIS/                    # ARM CMSIS library
│   └── STM32F0xx_HAL_Driver/    # ST HAL drivers
│
├── Makefile                      # Build configuration
├── STM32F051C6TX_FLASH.ld       # Linker script
│
├── UI.py                         # Main GUI application
├── prompt_enhancer.py           # Context enhancement engine
├── sendToAI.py                  # API communication
├── AutoRun.py                   # Build & flash automation
├── store.py                     # Vector database interface
├── find_multi.py                # Pin search logic
├── appendToC.py                 # Code formatting utils
│
├── Pins.json                    # STM32F051C6 pin database
├── requirements.txt             # Python dependencies
├── .env                         # API keys (create this)
└── README.md                    # This file
```

---

## 📊 Performance Metrics

### Compilation Success Rates
| Category | Without Context Enhancement | With Context Enhancement |
|----------|----------------------------|--------------------------:|
| Claude-3.5-Sonnet | 60% | **100%** |
| GPT-4 | 55% | 95% |
| Gemini Pro | 45% | 90% |

### Hardware Integration
- **9/9 test cases** successfully compiled
- **8/9 test cases** passed hardware validation (89%)
- Average build time: **4.2 seconds**
- Error recovery loops: **0-2 iterations** per project

### Test Coverage
✅ GPIO (LED control, button input)  
✅ ADC (single-channel, multi-channel)  
✅ PWM (TIM3, configurable duty cycle)  
✅ UART (transmit, receive)  
✅ I2C (RTC interfacing)  
✅ Timers (interrupts, delays)

---

## ⚠️ Limitations

### Current Constraints
1. **Single STM32 Family:** Optimized for STM32F051C6 (F0 series)
   - Extending to F4/F7/H7 requires database updates
   
2. **HAL Library Only:** Does not support:
   - Low-level register programming
   - RTOS integration (FreeRTOS, etc.)
   - Assembly optimization

3. **Hardware Validation:** Requires physical board for testing
   - No simulation/emulation support yet

4. **API Dependency:** Requires internet connection and Anthropic API subscription

5. **Error Recovery:** Limited to 3 correction attempts
   - Complex multi-peripheral conflicts may fail

### Known Issues
- **PWM Overshoot:** Some timer configurations show 3-5% frequency deviation
- **ADC Calibration:** Requires manual calibration for precision measurements
- **DMA Support:** Limited testing with DMA-based transfers

---

## 🤝 Contributing

Contributions are welcome! Areas for improvement:

### Priority Enhancements
1. **Multi-Platform Support**
   - Add STM32F4/F7/H7 families
   - AVR (Arduino) compatibility
   - ESP32 support

2. **Advanced Features**
   - RTOS code generation
   - DMA configuration
   - Low-power modes

3. **Testing Framework**
   - Automated hardware-in-the-loop testing
   - Simulation integration (QEMU)

4. **Documentation**
   - Video tutorials
   - Example project library
   - Troubleshooting guide

### How to Contribute
```bash
# Fork repository on GitHub
# Create feature branch
git checkout -b feature/your-feature-name

# Make changes and commit
git commit -am "Add new feature"

# Push to your fork
git push origin feature/your-feature-name

# Open Pull Request on GitHub
```

---

## 📄 License

This project is licensed under the MIT License - see [LICENSE](LICENSE) file for details.

---

## 🙏 Acknowledgments

**Author:** Maisha Magavha (MGVMAI001)  
**Supervisor:** Associate Professor Simon Winberg  
**Institution:** University of Cape Town, Electrical Engineering Department  
**Course:** EEE4022F/S - Final Year Project (2025)

### Special Thanks
- **Anthropic** for Claude-3.5-Sonnet API access
- **STMicroelectronics** for STM32 HAL libraries and documentation
- **ARM** for CMSIS and GNU toolchain
- **Open-source contributors** to ChromaDB, PyQt6, and st-link tools
- **Jina AI** for Jina embeddings v2 API access

### Research Context
This project was developed as part of graduate-level embedded systems research investigating AI-assisted code generation for microcontrollers. The work demonstrates that domain-specific context enhancement significantly improves AI performance in embedded programming tasks.

**Citation:**
```
Magavha, M. (2025). AI-Assisted STM32 Programming Interface: 
Bridging Natural Language and Embedded C Code Generation. 
Final Year Project Report, University of Cape Town.
```

---

## 📞 Support

### Troubleshooting
- **Build Errors:** Check `make clean` then rebuild
- **Flashing Fails:** Verify ST-Link connection with `st-info --probe`
- **API Errors:** Confirm `.env` file has valid `ANTHROPIC_API_KEY`
- **Permission Issues (Linux):** Ensure user in `plugdev` group

### Resources
- [STM32F051C6 Datasheet](https://www.st.com/resource/en/datasheet/stm32f051c6.pdf)
- [STM32F0 HAL Documentation](https://www.st.com/resource/en/user_manual/um1785-description-of-stm32f0-hal-and-lowlayer-drivers-stmicroelectronics.pdf)
- [Anthropic API Docs](https://docs.anthropic.com/)
- [ARM GCC Toolchain Guide](https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain)
- [Jina Embedding API](https://jina.ai/embeddings/)

### Contact
- **Email:** MGVMAI001@myuct.ac.za; magzmaisha@gmail.com
- **GitHub Issues:** [Report bugs or request features](https://github.com/yourusername/ai-stm32-interface/issues)

---

**⭐ If this project helps your research or learning, please consider starring the repository!**

---

*Last Updated: October 2025*
