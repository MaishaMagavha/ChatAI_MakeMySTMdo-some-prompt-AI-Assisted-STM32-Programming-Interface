#!/bin/bash

# This script renames specific files in the reusable_code directory
# to improve semantic and tag-based retrieval accuracy in the RAG system.
# Run this script from the root of your project directory: ./rename_files.sh

REUSABLE_DIR="./reusable_code"

# --- Renames for improved clarity and specificity ---
echo "Starting file renames in ${REUSABLE_DIR}..."

# 1. Rename HAL_GPIO_TogglePin.c to a combo name to match the popular query: "Toggle LED every 500ms using timer"
# NOTE: This assumes HAL_GPIO_TogglePin.c contains the *logic* (HAL_GPIO_TogglePin), 
# which is often the foundation for a Timer-based toggle.
mv "${REUSABLE_DIR}/HAL_GPIO_TogglePin.c" "${REUSABLE_DIR}/GPIO_LED_Toggle_Timer_Implementation.c"
if [ $? -eq 0 ]; then
    echo "✅ Renamed HAL_GPIO_TogglePin.c to GPIO_LED_Toggle_Timer_Implementation.c (Combo use case)"
fi

# 2. Renaming generic ADC file to be specific about the method (Software Polling)
mv "${REUSABLE_DIR}/ADC_MultiChannel_Without_DMA.c" "${REUSABLE_DIR}/ADC_MultiChannel_Software_Polling.c"
if [ $? -eq 0 ]; then
    echo "✅ Renamed ADC_MultiChannel_Without_DMA.c to ADC_MultiChannel_Software_Polling.c"
fi

# 3. Renaming SPI file to be specific about the method (Blocking Polling)
mv "${REUSABLE_DIR}/SPI_Slave_Receiver_Polling_Mode.c" "${REUSABLE_DIR}/SPI_Slave_Receiver_Blocking_Polling.c"
if [ $? -eq 0 ]; then
    echo "✅ Renamed SPI_Slave_Receiver_Polling_Mode.c to SPI_Slave_Receiver_Blocking_Polling.c"
fi

# 4. Renaming generic Timer file to a more descriptive Timebase Interrupt
mv "${REUSABLE_DIR}/HAL_Timer_Interrupt.c" "${REUSABLE_DIR}/Timer_Timebase_Interrupt_Setup.c"
if [ $? -eq 0 ]; then
    echo "✅ Renamed HAL_Timer_Interrupt.c to Timer_Timebase_Interrupt_Setup.c"
fi

# 5. Renaming generic Timer file to Basic Counter Mode
mv "${REUSABLE_DIR}/HAL_Timer_Counter_Mode.c" "${REUSABLE_DIR}/Timer_Basic_Counter_Mode.c"
if [ $? -eq 0 ]; then
    echo "✅ Renamed HAL_Timer_Counter_Mode.c to Timer_Basic_Counter_Mode.c"
fi

# 6. Renaming ADC Timer Trigger for channel specificity
mv "${REUSABLE_DIR}/ADC_Timer_Trigger.c" "${REUSABLE_DIR}/ADC_Regular_Channel_Timer_Trigger.c"
if [ $? -eq 0 ]; then
    echo "✅ Renamed ADC_Timer_Trigger.c to ADC_Regular_Channel_Timer_Trigger.c"
fi

echo -e "\nAll specified renames are complete. Please run 'python3 indexing.py' to rebuild your Chroma database."
