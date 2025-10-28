/**
 * @file DAC_wave_Generation.c
 * @brief Uses DAC1 Channel 1 (PA4) with a Timer and DMA to generate continuous
 * waveforms (e.g., a sine wave) from a lookup table.
 */

#include "hal_lib.h"

extern DAC_HandleTypeDef hdac1;
extern DMA_HandleTypeDef hdma_dac1; // DAC DMA handle
extern TIM_HandleTypeDef htim6; // Example Timer for wave timing

#define SINE_WAVE_SAMPLES 64
// Example sine wave lookup table (0-4095 for 12-bit)
const uint16_t Sine12bit[SINE_WAVE_SAMPLES] = {
    2048, 2247, 2441, 2627, 2800, 2956, 3093, 3208, 3299, 3365, 3406, 3420,
    3406, 3365, 3299, 3208, 3093, 2956, 2800, 2627, 2441, 2247, 2048, 1849,
    1655, 1469, 1296, 1140, 1003, 888, 797, 731, 690, 676, 690, 731,
    797, 888, 1003, 1140, 1296, 1469, 1655, 1849, 2048, 2048, 2048, 2048,
    2048, 2048, 2048, 2048, 2048, 2048, 2048, 2048, 2048, 2048, 2048, 2048,
    2048, 2048, 2048, 2048
};

/**
 * @brief Initializes the DMA channel for DAC1.
 */
static void DAC_DMA_Init(void)
{
    // 1. DMA controller clock enable
    __HAL_RCC_DMA1_CLK_ENABLE(); // Assuming DMA1 is used

    // 2. Configure DMA handle
    hdma_dac1.Instance = DMA1_Channel3; // Example: use DMA1 Channel 3
    hdma_dac1.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_dac1.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_dac1.Init.MemInc = DMA_MINC_ENABLE;
    hdma_dac1.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD; // DAC takes 16-bit data
    hdma_dac1.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
    hdma_dac1.Init.Mode = DMA_CIRCULAR; // Continuous waveform requires circular mode
    hdma_dac1.Init.Priority = DMA_PRIORITY_HIGH;

    HAL_DMA_Init(&hdma_dac1);

    // 3. Link DMA handle to DAC handle
    __HAL_LINKDMA(&hdac1, DMA_Handle1, hdma_dac1);
}

/**
 * @brief Sets up DAC1 Channel 1 for sine wave generation using TIM6 and DMA.
 *
 * @param frequency_hz The frequency of the resulting sine wave.
 * @return HAL_StatusTypeDef Status of the initiation.
 */
HAL_StatusTypeDef DAC_Init_Sine_Wave_DMA(uint32_t frequency_hz)
{
    DAC_ChannelConfTypeDef sConfig = {0};
    uint32_t sample_rate = frequency_hz * SINE_WAVE_SAMPLES; // Sample rate needed

    // 1. Initialize DMA
    DAC_DMA_Init();

    // 2. Initialize Timer 6 for the required sample rate
    // Assuming 72MHz clock, Prescaler=72-1 makes clock 1MHz.
    // Period = (1000000 / sample_rate) - 1
    HAL_Timer3_Init_Base(71, (1000000 / sample_rate) - 1); // Reuse Timer 3 init structure

    // 3. Configure DAC Trigger
    sConfig.DAC_Trigger = DAC_TRIGGER_T6_TRGO; // Use Timer 6 TRGO
    sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
    
    if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1) != HAL_OK) return HAL_ERROR;

    // 4. Start DAC and DMA transfer
    // The DAC is continuously updated by the DMA transfer in circular mode.
    return HAL_DAC_Start_DMA(&hdac1, DAC_CHANNEL_1, (uint32_t*)Sine12bit, SINE_WAVE_SAMPLES, DAC_ALIGN_12B_R);
}
