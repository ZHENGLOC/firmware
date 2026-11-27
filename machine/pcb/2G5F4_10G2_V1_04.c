#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

/*
 * Hongyavision HYWS-SGT0204S V1.04
 *
 * The active-low module-present inputs were verified using the UART gpio
 * command while inserting/removing the SFP modules without connected fiber:
 *   left cage:  GPIO37
 *   right cage: GPIO38
 * RX_LOS pins have not been identified.
 *
 * The first V1.04 build detected GPIO37 correctly but failed the EEPROM
 * read on SDA4. Other RTL8372 profiles using GPIO37/GPIO38 consistently
 * associate GPIO37 with logical port 3 / SDS0 / SDA3, and GPIO38 with
 * logical port 8 / SDS1 / SDA4. Both slots have since been tested at 10G.
 *
 * Keep V1.01's copper data port layout, flash and reset settings unchanged.
 */

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.n_sfp = 2,
	.log_to_phys_port = {0, 0, 0, 5, 1, 2, 3, 4, 6},
	.phys_to_log_port = {4, 5, 6, 7, 3, 8, 0, 0, 0},
	.is_sfp = {0, 0, 0, 1, 0, 0, 0, 0, 2},
	/* Left cage (physical port 5): logical 3 / SDS0 / SDA3 */
	.sfp_port[0].pin_detect = GPIO37,
	.sfp_port[0].pin_los = GPIO_NA,
	.sfp_port[0].pin_tx_disable = GPIO_NA,
	.sfp_port[0].sds = 0,
	.sfp_port[0].i2c = I2CBUS( GPIO41_I2C_SDA3_MDIO1, GPIO40_I2C_SCL3_MDC1 ),
	/* Right cage (physical port 6): logical 8 / SDS1 / SDA4 */
	.sfp_port[1].pin_detect = GPIO38,
	.sfp_port[1].pin_los = GPIO_NA,
	.sfp_port[1].pin_tx_disable = GPIO_NA,
	.sfp_port[1].sds = 1,
	.sfp_port[1].i2c = I2CBUS( GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1 ),
	/* Inherited from V1.01; reset button wiring is unverified on V1.04. */
	.reset_pin = GPIO_NA,
	.flash_sio = 1,
	/*
	 * Measured on this V1.04 hardware using an individual LED-pad walk
	 * over UART, with a working 10G SFP link as the reference.
	 * RJ45 1: 9/10 (white/blue), 2: 12/15, 3: 18/21, 4: 24/25.
	 * SFP1: 26/27 (1G-2.5G/10G), SFP2: 6/8.
	 * Applying the full mux over UART lit only SFP1's 10G lamp at 10G.
	 * SYS also remained dark on the stock firmware; leave it unchanged.
	 * Copper actual-link/speed verification is still pending.
	 */
	.high_leds = { .mux = LED_28_SYS | LED_29, .enable = LED_27 | LED_28_SYS | LED_29 },
	.port_led_set = { 0, 0, 0, 1, 0, 0, 0, 0, 1 },
	.led_sets = {
		{	/* Copper: white 2.5G; blue 1G/100M/10M link/activity */
			LEDS_2G5 | LEDS_LINK | LEDS_ACT,
			LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			0,
			0
		},
		{	/* SFP: separate 1G/2.5G and 10G indicators */
			LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_LINK | LEDS_ACT,
			LEDS_10G | LEDS_LINK | LEDS_ACT,
			0,
			0
		},
	},
	.led_mux_custom = 1,
	.led_mux = {
		0x3f, 0x3f, 0x3f, 0x3f, 0x3f,
		0x3f, 0x20, 0x3f, 0x21, 0x10,
		0x11, 0x3f, 0x14, 0x3f, 0x3f,
		0x15, 0x3f, 0x3f, 0x18, 0x3f,
		0x3f, 0x19, 0x3f, 0x3f, 0x1c,
		0x1d, 0x0c, 0x0d
	},
};

MACHINE_CUSTOM_INIT(
	/* Match the LED mode of the reference two-lamp layout. */
	reg_bit_set(RTL837X_REG_LED_MODE, 17);
	reg_bit_clear(RTL837X_REG_LED_MODE, 9);
	reg_bit_clear(RTL837X_REG_LED_MODE, 7);
	/* Enable the 12 measured port pads; preserve the upper nibble
	 * including the existing SYS/RLDP settings. */
	reg_read_m(RTL837X_REG_LED_GLB_IO_EN);
	sfr_mask_data(0, 0xff, 0x40);
	sfr_mask_data(1, 0xff, 0x97);
	sfr_mask_data(2, 0xff, 0x24);
	sfr_mask_data(3, 0x0f, 0x0f);
	reg_write_m(RTL837X_REG_LED_GLB_IO_EN);
)
