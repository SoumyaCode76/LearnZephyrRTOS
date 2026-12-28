#ifndef __SUPPORTING_H__
#define __SUPPORTING_H__


#include <zephyr/logging/log.h>
#include <zephyr/drivers/gpio.h>

typedef enum{
	NS_RED = 0,
	NS_YELLOW,
	NS_GREEN,
	EW_RED,
	EW_YELLOW,
	EW_GREEN
}TrafficLights_t;

extern struct gpio_dt_spec led[4];
extern TrafficLights_t traffic_light;

extern void display_message_and_set_light(TrafficLights_t light);

#endif
