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

/** @addtogroup spi_file
 * @author Andrew
 * @brief SPI transmit functions for STM32H7 (RM0433).
 *
 * Configure the peripheral and TSIZE with SPE clear. Enable SPI and set
 * CSTART once per master transfer. TXP indicates FIFO space, not completion.
 * For a finite transfer wait for EOT before disabling the peripheral.
 * @{
 */
#include <libopencm3/stm32/spi.h>

/** Enable the SPI peripheral. */
void spi_enable(uint32_t spi)
{
	SPI_CR1(spi) |= SPI_CR1_SPE;
}

/** Disable SPI. This also flushes the FIFOs. */
void spi_disable(uint32_t spi)
{
	SPI_CR1(spi) &= ~SPI_CR1_SPE;
}

/** Select master operation. */
void spi_set_master_mode(uint32_t spi)
{
	SPI_CFG2(spi) |= SPI_CFG2_MASTER;
}

/** Select simplex transmitter mode. */
void spi_set_transmit_only_mode(uint32_t spi)
{
	SPI_CFG2(spi) = (SPI_CFG2(spi) &
		~(SPI_CFG2_COMM_MASK << SPI_CFG2_COMM_SHIFT)) |
		SPI_CFG2_COMM_TX_ONLY;
}

/** Use the SSI bit for internal slave selection. */
void spi_enable_software_slave_management(uint32_t spi)
{
	SPI_CFG2(spi) |= SPI_CFG2_SSM;
}

/** Set the internal NSS input high. */
void spi_set_nss_high(uint32_t spi)
{
	SPI_CR1(spi) |= SPI_CR1_SSI;
}

/** Retain control of the alternate function pins while SPI is disabled. */
void spi_enable_gpio_control(uint32_t spi)
{
	SPI_CFG2(spi) |= SPI_CFG2_AFCNTR;
}

/** Select the master clock divider using an unshifted SPI_CFG1_MBR_DIV_* value. */
void spi_set_baudrate_prescaler(uint32_t spi, uint8_t baudrate)
{
	SPI_CFG1(spi) = (SPI_CFG1(spi) &
		~(SPI_CFG1_MBR_MASK << SPI_CFG1_MBR_SHIFT)) |
		((baudrate & SPI_CFG1_MBR_MASK) << SPI_CFG1_MBR_SHIFT);
}

/** Set the encoded frame size (number of bits minus one). */
void spi_set_data_size(uint32_t spi, uint16_t data_s)
{
	SPI_CFG1(spi) = (SPI_CFG1(spi) & ~SPI_CFG1_DSIZE_MASK) |
		(data_s & SPI_CFG1_DSIZE_MASK);
}

/** Set the transfer length in frames. Zero selects an endless transfer. */
void spi_set_transfer_size(uint32_t spi, uint16_t count)
{
	SPI_CR2(spi) = (SPI_CR2(spi) & ~SPI_CR2_TSIZE_MASK) | count;
}

/** Enable transmit DMA requests. */
void spi_enable_tx_dma(uint32_t spi)
{
	SPI_CFG1(spi) |= SPI_CFG1_TXDMAEN;
}

/** Disable transmit DMA requests. */
void spi_disable_tx_dma(uint32_t spi)
{
	SPI_CFG1(spi) &= ~SPI_CFG1_TXDMAEN;
}

/** Clear selected flags by writing a mask of SPI_IFCR_* bits. */
void spi_clear_flags(uint32_t spi, uint32_t flags)
{
	SPI_IFCR(spi) = flags;
}

/** Begin a master transfer after enabling SPI. */
void spi_start_transfer(uint32_t spi)
{
	SPI_CR1(spi) |= SPI_CR1_CSTART;
}

/** Write one byte without polling. Access width controls FIFO packing. */
void spi_write8(uint32_t spi, uint8_t data)
{
	SPI_TXDR8(spi) = data;
}

/** Write one halfword without polling. */
void spi_write(uint32_t spi, uint16_t data)
{
	SPI_TXDR16(spi) = data;
}

/** Wait for FIFO space and write one byte. */
void spi_send8(uint32_t spi, uint8_t data)
{
	while (!(SPI_SR(spi) & SPI_SR_TXP)) {
	}
	spi_write8(spi, data);
}

/** Wait for FIFO space and write one halfword. */
void spi_send(uint32_t spi, uint16_t data)
{
	while (!(SPI_SR(spi) & SPI_SR_TXP)) {
	}
	spi_write(spi, data);
}

/**@}*/
