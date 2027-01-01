#ifndef ESP32P4_SPI_H
#define ESP32P4_SPI_H

#include <stdint.h>

/*
 * ESP32-P4 (rev 3.x): two general purpose SPI controllers, GP-SPI2 and GP-SPI3 (SPI0 and SPI1 are the flash and the PSRAM). The instance
 * number is the number in the name of the controller: 2 and 3. Master only here. The registers of a controller are those of the
 * ESP32-S3; its clocks and its reset are in HP_SYS_CLKRST. The signals go to the pads through the GPIO matrix (dmspi_port_set_pins).
 * Registers: ESP32-P4 TRM, chapter SPI Controller; soc/spi_reg.h and hp_sys_clkrst_reg.h (hw_ver3) of ESP-IDF 6.1.
 */
#define ESP32P4_SPI_FIRST_INSTANCE      2U
#define ESP32P4_SPI_COUNT               2U
#define ESP32P4_SPI_BASE(i)             ((i) == 0U ? 0x500D0000UL : 0x500D1000UL)
#define ESP32P4_SPI_BUFFER_BYTES        64U             /* W0..W15: one transaction */
#define ESP32P4_SPI_SOURCE_HZ           480000000UL     /* SPLL, the default source of ESP-IDF */
#define ESP32P4_SPI_SOURCE_DIV          6U              /* ... divided to the 80 MHz clock of the master */
#define ESP32P4_SPI_CLOCK_HZ            (ESP32P4_SPI_SOURCE_HZ / ESP32P4_SPI_SOURCE_DIV)

/* Registers (offsets) */
#define SPI_CMD_REG                     0x00U
#define SPI_CTRL_REG                    0x08U
#define SPI_CLOCK_REG                   0x0CU
#define SPI_USER_REG                    0x10U
#define SPI_USER1_REG                   0x14U
#define SPI_MS_DLEN_REG                 0x1CU
#define SPI_MISC_REG                    0x20U
#define SPI_DMA_INT_CLR_REG             0x38U
#define SPI_DMA_INT_RAW_REG             0x3CU
#define SPI_W0_REG                      0x98U
#define SPI_SLAVE_REG                   0xE0U
#define SPI_CLK_GATE_REG                0xE8U

#define SPI_CMD_UPDATE                  (1UL << 23)
#define SPI_CMD_USR                     (1UL << 24)
#define SPI_CTRL_RD_BIT_ORDER           (1UL << 23)     /* the field [24:23] = 1: LSB first */
#define SPI_CTRL_WR_BIT_ORDER           (1UL << 25)     /* the field [26:25] = 1 */
#define SPI_CLOCK_CLK_EQU_SYSCLK        (1UL << 31)
#define SPI_USER_DOUTDIN                (1UL << 0)      /* full duplex */
#define SPI_USER_CS_HOLD                (1UL << 6)
#define SPI_USER_CS_SETUP               (1UL << 7)
#define SPI_USER_CK_OUT_EDGE            (1UL << 9)
#define SPI_USER_USR_MOSI               (1UL << 27)
#define SPI_USER_USR_MISO               (1UL << 28)
#define SPI_MISC_CS0_DIS                (1UL << 0)
#define SPI_MISC_CK_IDLE_EDGE           (1UL << 29)
#define SPI_DMA_INT_TRANS_DONE          (1UL << 12)
#define SPI_CLK_GATE_CLK_EN             (1UL << 0)
#define SPI_CLK_GATE_MST_CLK_ACTIVE     (1UL << 1)
#define SPI_CLK_GATE_MST_CLK_SEL        (1UL << 2)      /* 1: the clock of the master from HP_SYS_CLKRST */

/* HP_SYS_CLKRST: the clocks of the registers, the clock of the master (source, dividers, enables) and the reset of the controllers */
#define ESP32P4_CLKRST_BASE             0x500E6000UL
#define ESP32P4_SOC_CLK_CTRL1_REG       (ESP32P4_CLKRST_BASE + 0x18UL)
#define ESP32P4_SPI_SYS_CLK_EN(i)       (1UL << (i))                    /* GPSPI2: bit 0, GPSPI3: bit 1 */
#define ESP32P4_SOC_CLK_CTRL2_REG       (ESP32P4_CLKRST_BASE + 0x1CUL)
#define ESP32P4_SPI_APB_CLK_EN(i)       (1UL << (19U + (i)))            /* GPSPI2: bit 19, GPSPI3: bit 20 */
#define ESP32P4_PERI_CLK_CTRL116_REG    (ESP32P4_CLKRST_BASE + 0x80UL)
#define ESP32P4_PERI_CLK_CTRL117_REG    (ESP32P4_CLKRST_BASE + 0x84UL)
#define ESP32P4_HP_RST_EN2_REG          (ESP32P4_CLKRST_BASE + 0xC8UL)
#define ESP32P4_SPI_RST_BIT(i)          (1UL << (7U + (i)))             /* SPI2: bit 7, SPI3: bit 8 */
/* PERI_CLK_CTRL116: GPSPI2 source [2:0], HS enable 3, HS divider [11:4], master divider [19:12], master enable 20; GPSPI3 source [23:21],
 * HS enable 24, its HS divider [31:25] (7 bits). PERI_CLK_CTRL117: GPSPI3 master divider [15:8], master enable 16. */
#define ESP32P4_SPI_CLK_SRC_SPLL        4UL
#define ESP32P4_SPI2_CLK_SRC_S          0U
#define ESP32P4_SPI2_HS_CLK_EN          (1UL << 3)
#define ESP32P4_SPI2_HS_DIV_S           4U
#define ESP32P4_SPI2_MST_DIV_S          12U
#define ESP32P4_SPI2_MST_CLK_EN         (1UL << 20)
#define ESP32P4_SPI3_CLK_SRC_S          21U
#define ESP32P4_SPI3_HS_CLK_EN          (1UL << 24)
#define ESP32P4_SPI3_HS_DIV_S           25U
#define ESP32P4_SPI3_MST_DIV_S          8U
#define ESP32P4_SPI3_MST_CLK_EN         (1UL << 16)

/* GPIO matrix and IO MUX */
#define ESP32P4_GPIO_BASE               0x500E0000UL
#define ESP32P4_GPIO_FUNC_IN_SEL_REG(s) (ESP32P4_GPIO_BASE + 0x158UL + 4UL * (s))
#define ESP32P4_GPIO_FUNC_OUT_SEL_REG(p) (ESP32P4_GPIO_BASE + 0x558UL + 4UL * (p))
#define ESP32P4_GPIO_IN_SEL_ROUTED      (1UL << 7)
#define ESP32P4_GPIO_CONST_ZERO_INPUT   0x3EUL
#define ESP32P4_IO_MUX_REG(pad)         (0x500E1004UL + 4UL * (pad))
#define ESP32P4_IO_MUX_IE               (1UL << 9)
#define ESP32P4_IO_MUX_MCU_SEL_S        12U
#define ESP32P4_IO_MUX_MCU_SEL_M        (7UL << ESP32P4_IO_MUX_MCU_SEL_S)
#define ESP32P4_IO_MUX_FUNC_GPIO        1UL
/* Signals of the GPIO matrix (gpio_sig_map.h): the same index for the input and the output */
#define ESP32P4_SPI_SIG_CLK(i)          ((i) == 0U ? 53UL : 47UL)
#define ESP32P4_SPI_SIG_MISO(i)         ((i) == 0U ? 54UL : 48UL)       /* "Q" */
#define ESP32P4_SPI_SIG_MOSI(i)         ((i) == 0U ? 55UL : 49UL)       /* "D" */
#define ESP32P4_SPI_SIG_CS0(i)          ((i) == 0U ? 62UL : 52UL)

#endif /* ESP32P4_SPI_H */
