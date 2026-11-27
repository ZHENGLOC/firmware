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
 * Keep the V1.01 copper port layout, SerDes/I2C assignments, flash, reset
 * and LED settings as the starting point; these are not all verified on V1.04.
 */

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.n_sfp = 2,
	.log_to_phys_port = {0, 0, 0, 6, 1, 2, 3, 4, 5},
	.phys_to_log_port = {4, 5, 6, 7, 8, 3, 0, 0, 0},
	.is_sfp = {0, 0, 0, 2, 0, 0, 0, 0, 1},
	/* Left cage (physical port 5): active-low module presence */
	.sfp_port[0].pin_detect = GPIO37,
	.sfp_port[0].pin_los = GPIO_NA,
	.sfp_port[0].pin_tx_disable = GPIO_NA,
	.sfp_port[0].sds = 1,
	.sfp_port[0].i2c = I2CBUS( GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1 ),
	/* Right cage (physical port 6): active-low module presence */
	.sfp_port[1].pin_detect = GPIO38,
	.sfp_port[1].pin_los = GPIO_NA,
	.sfp_port[1].pin_tx_disable = GPIO_NA,
	.sfp_port[1].sds = 0,
	.sfp_port[1].i2c = I2CBUS( GPIO41_I2C_SDA3_MDIO1, GPIO40_I2C_SCL3_MDC1 ),
	/* Inherited from V1.01; reset button wiring is unverified on V1.04. */
	.reset_pin = GPIO_NA,
	.flash_sio = 1,
	.high_leds = { .mux = LED_27 | LED_29, .enable = LED_28_SYS | LED_29 },
	.port_led_set = { 0, 0, 0, 0, 0, 0, 0, 0, 0},
	.led_sets = { { LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT | LEDS_10G,
			LEDS_2G5 | LEDS_LINK | LEDS_10G,
			LEDS_1G | LEDS_LINK,
			0 },
		    },
};

/* Keep the V1.01 LED workaround until V1.04's LEDs can be tested. */
MACHINE_CUSTOM_INIT(
	reg_bit_set(RTL837X_REG_LED_GLB_IO_EN, 6);
)
