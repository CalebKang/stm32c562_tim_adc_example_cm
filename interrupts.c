/*
 * interrupts.c
 *
 *  Created on: Jun 22, 2026
 *      Author: calebkang
 */
#include "main.h"


extern uint16_t ADC1_INJ_RawData[ADC1_INJ_BUFFER_SIZE];

/**
  * brief:
  * retval:
  */
void LPDMA1_CH0_IRQHandler(void)
{
  if (LL_DMA_IsActiveFlag_MIS(LPDMA1, LL_DMA_CHANNEL_0) == 0U)
  {
    return;
  }

  if(LL_DMA_IsActiveFlag_TC(LL_LPDMA1_CH0) == 1)
  {
    LL_DMA_ClearFlag_TC(LL_LPDMA1_CH0);
  }
}

/**
  * brief:
  * retval:
  */
void LPDMA2_CH0_IRQHandler(void)
{
  if (LL_DMA_IsActiveFlag_MIS(LPDMA2, LL_DMA_CHANNEL_0) == 0U)
  {
    return;
  }

  if(LL_DMA_IsActiveFlag_TC(LL_LPDMA2_CH0) == 1)
  {
    LL_DMA_ClearFlag_TC(LL_LPDMA2_CH0);
  }
}


/**
  * brief:
  * retval:
  */
void TIM1_BRK_TERR_IERR_IRQHandler(void)
{
  if(LL_TIM_IsActiveFlag_BRK(TIM1) == 1)
  {
    LL_TIM_ClearFlag_BRK(TIM1);
    LL_TIM_DisableBRK(TIM1);
  }
}


/**
  * brief:
  * retval:
  */
void ADC1_IRQHandler(void)
{
  if(LL_ADC_IsActiveFlag(ADC1, LL_ADC_FLAG_JEOS) == 1)
  {
    ADC1_INJ_RawData[0] = LL_ADC_INJ_ReadConversionData8(ADC1, LL_ADC_INJ_RANK_1);
    ADC1_INJ_RawData[1] = LL_ADC_INJ_ReadConversionData8(ADC1, LL_ADC_INJ_RANK_2);
    ADC1_INJ_RawData[2] = LL_ADC_INJ_ReadConversionData8(ADC1, LL_ADC_INJ_RANK_3);
    ADC1_INJ_RawData[3] = LL_ADC_INJ_ReadConversionData8(ADC1, LL_ADC_INJ_RANK_4);

    LL_ADC_ClearFlag_JEOS(ADC1);
  }
}












