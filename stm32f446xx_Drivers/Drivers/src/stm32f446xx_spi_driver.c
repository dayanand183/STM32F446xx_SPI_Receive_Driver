/*
 * stm32f446xx_spi_driver.c
 *
 *  Created on: 06-Feb-2026
 *      Author: dayanand
 */

#include "stm32f446xx_spi_driver.h"


void SPI_InIt(SPI_Handle_t *pSPIHandle)
{
	// 1. SPI CLock configuration
	SPI_PclkControl(pSPIHandle->pSPIx, ENABLE);

	// 2. Configure the CR1 register
	 uint32_t temp = 0;

	 temp |= pSPIHandle->SPIConfig.DeviceMode << SPI_MASTERMODE;

	 // 3. configure the Bus Configuration
	 if(pSPIHandle->SPIConfig.BusConfig == SPI_FULL_DUPLEX)
	 {
		 // BIDI mode must be cleared
		 temp &= ~(1<<SPI_CR1_BIDIMODE);
	 }
	 else if(pSPIHandle->SPIConfig.BusConfig == SPI_HALF_DUPLEX)
	 {
		 // BIDI mode must be Set
		 temp |= (1<<SPI_CR1_BIDIMODE);
	 }
	 else
	 {
		 // BIDI mode must be cleared
		 temp &= ~(1<<SPI_CR1_BIDIMODE);
		 // BIDI mode must be Set
		 temp |= (1<<SPI_CR1_RXONLY);
	 }

	 // 4. Configure the clock speed
	 temp |= pSPIHandle->SPIConfig.SclkSpeed << SPI_CR1_BR;

	 // 5. Configure the Data Frame Format
	 temp |= pSPIHandle->SPIConfig.DFF << SPI_CR1_DFF;

	 // 6. Configure the CPOL
	 temp |= pSPIHandle->SPIConfig.CPOL << SPI_CR1_CPOL;

	 // 7. Configure the CPHA
	 temp |= pSPIHandle->SPIConfig.CPHA << SPI_CR1_CPHA;

	 // 8. Configure the SSM
	 temp |= pSPIHandle->SPIConfig.SSM << SPI_CR1_SSM;

	 pSPIHandle->pSPIx->CR1 |= temp;
}


void SPI_DeInIt(SPI_RegDef_t *pSPIx)
{
	if(pSPIx == SPI1)
	{
		SPI1_REG_RESET();
	}
	else if(pSPIx == SPI2)
	{
		SPI2_REG_RESET();
	}
	else if(pSPIx == SPI3)
	{
		SPI3_REG_RESET();
	}
	else if(pSPIx == SPI4)
	{
		SPI4_REG_RESET();
	}
}

void SPI_PclkControl(SPI_RegDef_t *pSPIx, uint8_t enordis)
{
	if(enordis == ENABLE)
	{
		if(pSPIx == SPI1)
		{
			SPI1_PLCK_EN();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PLCK_EN();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PLCK_EN();
		}
		else if(pSPIx == SPI4)
		{
			SPI4_PLCK_EN();
		}
	}
	else
	{
		if(pSPIx == SPI1)
		{
			SPI1_PLCK_DIS();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PLCK_DIS();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PLCK_DIS();
		}
		else if(pSPIx == SPI4)
		{
			SPI4_PLCK_DIS();
		}
	}
}


void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxbuffer, uint32_t len)
{
	while(len > 0)
	{
		while(SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);
		if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
		{
			// 16 bit DFF
			// 1. load the data into the DR
			pSPIx->DR = *((uint16_t *)pTxbuffer);
			len--;
			len--;
			(uint16_t *)pTxbuffer++;
		}
		else
		{
			pSPIx->DR = *pTxbuffer;
			len--;
			pTxbuffer++;
		}

	}
}

void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxbuffer, uint32_t len)
{
	while(len > 0)
	{
		while(SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);
		if(pSPIx->CR1 & ( 1 << SPI_CR1_DFF))
		{
			// 16 bit DFF
			// 1. load the data from DR to register
			*((uint16_t *)pRxbuffer) = pSPIx->DR;
			len--;
			len--;
			(uint16_t *)pRxbuffer++;
		}
		else
		{
			*pRxbuffer = pSPIx->DR;
			len--;
			pRxbuffer++;
		}
	}
}


uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint8_t flag)
{
	if(pSPIx->SR & flag)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}
