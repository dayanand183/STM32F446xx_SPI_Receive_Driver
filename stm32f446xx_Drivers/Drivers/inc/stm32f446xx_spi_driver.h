/*
 * stm32f446xx_spi_driver.h
 *
 *  Created on: 06-Feb-2026
 *      Author: dayanand
 */

#ifndef INC_STM32F446XX_SPI_DRIVER_H_
#define INC_STM32F446XX_SPI_DRIVER_H_

#include "stm32f446xx.h"

/*
 * Config structure for the SPI
 */
typedef struct
{
	uint8_t DeviceMode;				/* Refer from @SPI_DEVICE_MODE */
	uint8_t BusConfig;				/* Refer from @SPI_BUS_CONFIGURATION */
	uint8_t SclkSpeed;				/* Refer from @SPI_CLOCK_SPEED */
	uint8_t CPOL;					/* Refer from @SPI_CPOL */
	uint8_t CPHA;					/* Refer from @SPI_CPHA */
	uint8_t DFF;					/* Refer from @SPI_DFF */
	uint8_t SSM;					/* Refer from @SPI_SSM */
}SPI_Config_t;


/*
 * Structure create for the SPI peripheral and Config
 */
typedef struct
{
	SPI_RegDef_t *pSPIx;
	SPI_Config_t SPIConfig;
}SPI_Handle_t;

/*
 * @SPI_DEVICE_MODE
 */

#define SPI_SLAVEMODE				0
#define SPI_MASTERMODE				1

/*
 * @SPI_BUS_CONFIGURATION
 */

#define SPI_FULL_DUPLEX				1
#define SPI_HALF_DUPLEX				2
#define SPI_SIMPLEX_RX_ONLY			3

/*
 * @SPI_CLOCK_SPEED
 */

#define SPI_SCLK_SPEED_DIV2			0
#define SPI_SCLK_SPEED_DIV4			1
#define SPI_SCLK_SPEED_DIV8			2
#define SPI_SCLK_SPEED_DIV16		3
#define SPI_SCLK_SPEED_DIV32		4
#define SPI_SCLK_SPEED_DIV64		5
#define SPI_SCLK_SPEED_DIV128		6
#define SPI_SCLK_SPEED_DIV256		7

/*
 * @CPOL
 */

#define SPI_CPOL_LOW				0
#define SPI_CPOL_HIGH				1

/*
 * @CPHA
 */

#define SPI_CPHA_LOW				0
#define SPI_CPHA_HIGH				1

/*
 * @SPI_DFF
 */

#define SPI_DFF_8BITS				0
#define SPI_DFF_16BITS				1

/*
 * @SPI_SSM
 */
#define SPI_SSM_EN					1
#define SPI_SSM_DI					0

#define SPI_TXE_FLAG				(1<<SPI_SR_TXE)
#define SPI_RXNE_FLAG				(1<<SPI_SR_RXNE)


void SPI_InIt(SPI_Handle_t *pSPIHandle);
void SPI_DeInIt(SPI_RegDef_t *pSPIx);

void SPI_PclkControl(SPI_RegDef_t *pSPIx, uint8_t enordis);

void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxbuffer, uint32_t len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx,uint8_t *pRxbuffer, uint32_t len);

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint8_t flag);

#endif /* INC_STM32F446XX_SPI_DRIVER_H_ */
