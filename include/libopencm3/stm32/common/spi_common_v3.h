/*
 * This file is part of the libopencm3 project.
 *
 * This library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library.  If not, see <http://www.gnu.org/licenses/>.
 */

/** @addtogroup spi_defines
 * @author Andrew
 * @brief SPI with CFG1/CFG2 and separate TXDR/RXDR (STM32H7).
 * @{
 */
#ifndef LIBOPENCM3_SPI_COMMON_V3_H
#define LIBOPENCM3_SPI_COMMON_V3_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/stm32/memorymap.h>

#define SPI1				SPI1_BASE
#define SPI2				SPI2_BASE
#define SPI3				SPI3_BASE
#define SPI4				SPI4_BASE
#define SPI5				SPI5_BASE
#define SPI6				SPI6_BASE

#define SPI_CR1(spi_base)		MMIO32((spi_base) + 0x00)
#define SPI_CR2(spi_base)		MMIO32((spi_base) + 0x04)
#define SPI_CFG1(spi_base)		MMIO32((spi_base) + 0x08)
#define SPI_CFG2(spi_base)		MMIO32((spi_base) + 0x0c)
#define SPI_IER(spi_base)		MMIO32((spi_base) + 0x10)
#define SPI_SR(spi_base)		MMIO32((spi_base) + 0x14)
#define SPI_IFCR(spi_base)		MMIO32((spi_base) + 0x18)
#define SPI_TXDR(spi_base)		MMIO32((spi_base) + 0x20)
#define SPI_TXDR16(spi_base)		MMIO16((spi_base) + 0x20)
#define SPI_TXDR8(spi_base)		MMIO8((spi_base) + 0x20)
#define SPI_RXDR(spi_base)		MMIO32((spi_base) + 0x30)
#define SPI_RXDR16(spi_base)		MMIO16((spi_base) + 0x30)
#define SPI_RXDR8(spi_base)		MMIO8((spi_base) + 0x30)

#define SPI_CR1_SSI			(1U << 12)
#define SPI_CR1_CSTART			(1U << 9)
#define SPI_CR1_SPE			(1U << 0)
#define SPI_CR2_TSIZE_MASK		0xffffU

#define SPI_CFG1_MBR_SHIFT		28
#define SPI_CFG1_MBR_MASK		0x7U
#define SPI_CFG1_MBR_DIV_2		0U
#define SPI_CFG1_MBR_DIV_4		1U
#define SPI_CFG1_MBR_DIV_8		2U
#define SPI_CFG1_MBR_DIV_16		3U
#define SPI_CFG1_MBR_DIV_32		4U
#define SPI_CFG1_MBR_DIV_64		5U
#define SPI_CFG1_MBR_DIV_128		6U
#define SPI_CFG1_MBR_DIV_256		7U
#define SPI_CFG1_TXDMAEN		(1U << 15)
#define SPI_CFG1_DSIZE_MASK		0x1fU
#define SPI_CFG1_DSIZE_8BIT		7U
#define SPI_CFG1_DSIZE_16BIT		15U

#define SPI_CFG2_AFCNTR			(1U << 31)
#define SPI_CFG2_SSM			(1U << 26)
#define SPI_CFG2_CPOL			(1U << 25)
#define SPI_CFG2_CPHA			(1U << 24)
#define SPI_CFG2_LSBFRST		(1U << 23)
#define SPI_CFG2_MASTER			(1U << 22)
#define SPI_CFG2_COMM_SHIFT		17
#define SPI_CFG2_COMM_MASK		0x3U
#define SPI_CFG2_COMM_TX_ONLY		(1U << SPI_CFG2_COMM_SHIFT)

#define SPI_SR_MODF			(1U << 9)
#define SPI_SR_TIFRE			(1U << 8)
#define SPI_SR_CRCE			(1U << 7)
#define SPI_SR_OVR			(1U << 6)
#define SPI_SR_UDR			(1U << 5)
#define SPI_SR_EOT			(1U << 3)
#define SPI_SR_TXP			(1U << 1)
#define SPI_SR_RXP			(1U << 0)

#define SPI_IFCR_TSERFC			(1U << 11)
#define SPI_IFCR_SUSPC			(1U << 10)
#define SPI_IFCR_MODFC			(1U << 9)
#define SPI_IFCR_TIFREC			(1U << 8)
#define SPI_IFCR_CRCEC			(1U << 7)
#define SPI_IFCR_OVRC			(1U << 6)
#define SPI_IFCR_UDRC			(1U << 5)
#define SPI_IFCR_TXTFC			(1U << 4)
#define SPI_IFCR_EOTC			(1U << 3)

BEGIN_DECLS

void spi_enable(uint32_t spi);
void spi_disable(uint32_t spi);
void spi_set_master_mode(uint32_t spi);
void spi_set_transmit_only_mode(uint32_t spi);
void spi_enable_software_slave_management(uint32_t spi);
void spi_set_nss_high(uint32_t spi);
void spi_enable_gpio_control(uint32_t spi);
void spi_set_baudrate_prescaler(uint32_t spi, uint8_t baudrate);
void spi_set_data_size(uint32_t spi, uint16_t data_s);
void spi_set_transfer_size(uint32_t spi, uint16_t count);
void spi_enable_tx_dma(uint32_t spi);
void spi_disable_tx_dma(uint32_t spi);
void spi_clear_flags(uint32_t spi, uint32_t flags);
void spi_start_transfer(uint32_t spi);
void spi_write8(uint32_t spi, uint8_t data);
void spi_write(uint32_t spi, uint16_t data);
void spi_send8(uint32_t spi, uint8_t data);
void spi_send(uint32_t spi, uint16_t data);

END_DECLS

#endif
/**@}*/
