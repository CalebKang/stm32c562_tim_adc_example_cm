/*
 * initialize.c
 *
 *  Created on: Jun 22, 2026
 *      Author: calebkang
 */
#include "main.h"


#define ADC_DELAY_CALIB_ENABLE_CPU_CYCLES (LL_ADC_DELAY_CALIB_ENABLE_ADC_CYCLES * 4U)

uint16_t ADC1_RawData[ADC1_DMA_BUFFER_SIZE];
uint16_t ADC1_INJ_RawData[ADC1_INJ_BUFFER_SIZE];
uint32_t ADC1_DMA_LLI_BUF[LL_DMA_NODE_REGISTER_NUM];

uint16_t ADC2_RawData[ADC2_DMA_BUFFER_SIZE];
uint32_t ADC2_DMA_LLI_BUF[LL_DMA_NODE_REGISTER_NUM];


static inline void DelayUs(uint32_t delay_us)
{
  volatile uint32_t wait_loop_index = ((delay_us * (SystemCoreClock >> 19U)) >> 2U);
  while (wait_loop_index != 0U)
  {
    wait_loop_index--;
  }
}

/**
  * brief:
  * retval:
  */
void initialize_peripheral(void)
{
  /* ADC1 Regular*/
  uint32_t wait_loop_index = (ADC_DELAY_CALIB_ENABLE_CPU_CYCLES >> 1U);

  LL_ADC_Disable(ADC1);
  LL_ADC_ClearFlag_ADRDY(ADC1);
  while (LL_ADC_IsEnabled(ADC1) != 0U)
  {
  };

  LL_ADC_DisableDeepPowerDown(ADC1);
  LL_ADC_EnableInternalRegulator(ADC1);
  DelayUs(LL_ADC_DELAY_INTERNAL_REGUL_STAB_US);
  LL_ADC_StartCalibration(ADC1, LL_ADC_IN_SINGLE_ENDED);
  while (LL_ADC_IsCalibrationOnGoing(ADC1) != 0U)
  {
  };

  while (wait_loop_index != 0U)
  {
    wait_loop_index--;
  }

  LL_ADC_ClearFlag_ADRDY(ADC1);
  LL_ADC_Enable(ADC1);
  while (LL_ADC_IsActiveFlag_ADRDY(ADC1) == 0U)
  {
    if (LL_ADC_IsEnabled(ADC1) == 0U)
    {
      LL_ADC_Enable(ADC1);
    }
  }

  LL_Delay_NoISR(10);

  /* start regular adc dma */
  LL_DMA_ConfigAddresses(LL_LPDMA1_CH0, LL_ADC_DMA_GetRegAddr(ADC1, LL_ADC_DMA_REG_REGULAR_DATA), (uint32_t)ADC1_RawData);
  LL_DMA_SetBlkDataLength(LL_LPDMA1_CH0, ADC1_DMA_BUFFER_SIZE * 2);
  LL_DMA_ClearFlag(LL_LPDMA1_CH0, LL_DMA_FLAG_ALL);
  LL_DMA_EnableIT(LL_LPDMA1_CH0, LL_DMA_IT_TC);
  LL_DMA_SetLinkedListBaseAddr(LPDMA1_CH0, (uint32_t)&ADC1_DMA_LLI_BUF);
  LL_DMA_ConfigLinkUpdate(LPDMA1_CH0, LL_DMA_UPDATE_ALL, (uint32_t)&ADC1_DMA_LLI_BUF);

  ADC1_DMA_LLI_BUF[LL_DMA_NODE_CTR1_REG_OFFSET] = LL_DMA_SRC_ADDR_FIXED | LL_DMA_SRC_DATA_WIDTH_HALFWORD | LL_DMA_DEST_ADDR_INCREMENTED | LL_DMA_DEST_DATA_WIDTH_HALFWORD;
  ADC1_DMA_LLI_BUF[LL_DMA_NODE_CTR2_REG_OFFSET] = LL_LPDMA1_REQUEST_ADC1 | LL_DMA_DIRECTION_PERIPH_TO_MEMORY;
  ADC1_DMA_LLI_BUF[LL_DMA_NODE_CLLR_REG_OFFSET] = LL_DMA_UPDATE_ALL | ((uint32_t)&ADC1_DMA_LLI_BUF & DMA_CLLR_LA);
  ADC1_DMA_LLI_BUF[LL_DMA_NODE_CBR1_REG_OFFSET] = LL_DMA_READ_REG(LL_LPDMA1_CH0, CBR1);
  ADC1_DMA_LLI_BUF[LL_DMA_NODE_CSAR_REG_OFFSET] = LL_DMA_READ_REG(LL_LPDMA1_CH0, CSAR);
  ADC1_DMA_LLI_BUF[LL_DMA_NODE_CDAR_REG_OFFSET] = LL_DMA_READ_REG(LL_LPDMA1_CH0, CDAR);

  LL_DMA_EnableChannel(LL_LPDMA1_CH0);
  LL_ADC_REG_SetDataTransferMode(ADC1, LL_ADC_REG_DMA_TRANSFER_UNLIMITED);
  LL_ADC_REG_StartConversion(ADC1);

  /* ADC1 Injected */
  LL_ADC_EnableIT(ADC1, LL_ADC_IT_JEOS);
  LL_ADC_INJ_StartConversion(ADC1);


  /* ADC2 */
  wait_loop_index = (ADC_DELAY_CALIB_ENABLE_CPU_CYCLES >> 1U);

  LL_ADC_Disable(ADC2);
  LL_ADC_ClearFlag_ADRDY(ADC2);
  while (LL_ADC_IsEnabled(ADC2) != 0U)
  {
  };

  LL_ADC_DisableDeepPowerDown(ADC2);
  LL_ADC_EnableInternalRegulator(ADC2);
  DelayUs(LL_ADC_DELAY_INTERNAL_REGUL_STAB_US);
  LL_ADC_StartCalibration(ADC2, LL_ADC_IN_SINGLE_ENDED);
  while (LL_ADC_IsCalibrationOnGoing(ADC2) != 0U)
  {
  };

  while (wait_loop_index != 0U)
  {
    wait_loop_index--;
  }

  LL_ADC_ClearFlag_ADRDY(ADC2);
  LL_ADC_Enable(ADC2);
  while (LL_ADC_IsActiveFlag_ADRDY(ADC2) == 0U)
  {
    if (LL_ADC_IsEnabled(ADC2) == 0U)
    {
      LL_ADC_Enable(ADC2);
    }
  }

  LL_Delay_NoISR(10);

  /* start regular adc dma */
  LL_DMA_ConfigAddresses(LL_LPDMA2_CH0, LL_ADC_DMA_GetRegAddr(ADC2, LL_ADC_DMA_REG_REGULAR_DATA), (uint32_t)ADC2_RawData);
  LL_DMA_SetBlkDataLength(LL_LPDMA2_CH0, ADC2_DMA_BUFFER_SIZE * 2);
  LL_DMA_ClearFlag(LL_LPDMA2_CH0, LL_DMA_FLAG_ALL);
  LL_DMA_EnableIT(LL_LPDMA2_CH0, LL_DMA_IT_TC);
  LL_DMA_SetLinkedListBaseAddr(LL_LPDMA2_CH0, (uint32_t)&ADC2_DMA_LLI_BUF);
  LL_DMA_ConfigLinkUpdate(LL_LPDMA2_CH0, LL_DMA_UPDATE_ALL, (uint32_t)&ADC2_DMA_LLI_BUF);

  ADC2_DMA_LLI_BUF[LL_DMA_NODE_CTR1_REG_OFFSET] = LL_DMA_SRC_ADDR_FIXED | LL_DMA_SRC_DATA_WIDTH_HALFWORD | LL_DMA_DEST_ADDR_INCREMENTED | LL_DMA_DEST_DATA_WIDTH_HALFWORD;
  ADC2_DMA_LLI_BUF[LL_DMA_NODE_CTR2_REG_OFFSET] = LL_LPDMA2_REQUEST_ADC2 | LL_DMA_DIRECTION_PERIPH_TO_MEMORY;
  ADC2_DMA_LLI_BUF[LL_DMA_NODE_CLLR_REG_OFFSET] = LL_DMA_UPDATE_ALL | ((uint32_t)&ADC2_DMA_LLI_BUF & DMA_CLLR_LA);
  ADC2_DMA_LLI_BUF[LL_DMA_NODE_CBR1_REG_OFFSET] = LL_DMA_READ_REG(LL_LPDMA2_CH0, CBR1);
  ADC2_DMA_LLI_BUF[LL_DMA_NODE_CSAR_REG_OFFSET] = LL_DMA_READ_REG(LL_LPDMA2_CH0, CSAR);
  ADC2_DMA_LLI_BUF[LL_DMA_NODE_CDAR_REG_OFFSET] = LL_DMA_READ_REG(LL_LPDMA2_CH0, CDAR);

  LL_DMA_EnableChannel(LL_LPDMA2_CH0);
  LL_ADC_REG_SetDataTransferMode(ADC2, LL_ADC_REG_DMA_TRANSFER_UNLIMITED);
  LL_ADC_REG_StartConversion(ADC2);



  /* TIM1 */
  LL_TIM_ClearFlag_BRK(TIM1);
  LL_TIM_EnableBRK(TIM1);
  LL_TIM_EnableIT_BRK(TIM1);

  LL_TIM_OC_SetCompareCH1(TIM1, 0);
  LL_TIM_CC_EnableChannel(TIM1, LL_TIM_CHANNEL_CH1);
  LL_TIM_CC_EnableChannel(TIM1, LL_TIM_CHANNEL_CH1N);
  LL_TIM_CC_EnableChannel(TIM1, LL_TIM_CHANNEL_CH2);
  LL_TIM_CC_EnableChannel(TIM1, LL_TIM_CHANNEL_CH2N);
  LL_TIM_CC_EnableChannel(TIM1, LL_TIM_CHANNEL_CH3);
  LL_TIM_CC_EnableChannel(TIM1, LL_TIM_CHANNEL_CH3N);
  LL_TIM_EnableAllOutputs(TIM1);
  LL_TIM_EnableCounter(TIM1);


  /* SPI2 */

}

















