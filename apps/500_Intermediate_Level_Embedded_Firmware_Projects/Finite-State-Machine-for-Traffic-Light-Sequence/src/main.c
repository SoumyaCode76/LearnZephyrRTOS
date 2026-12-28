/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/timeutil.h>
#include "supporting_functions.h"

/* 1000 msec = 1 sec */
#define SLEEP_TIME_MS   (1000)

/* The devicetree node identifier for the "led0" alias. */
#define LED0_NODE DT_ALIAS(user_leds)

#define THREAD_LIGHTS_STACK_SIZE 	(1536U)
#define THREAD_TIMER_STACK_SIZE 	(1536U)

#define THREAD_LIGHTS_PRIO 	(2)
#define THREAD_TIMER_PRIO	(1)

#define NUM_OF_ARGS		(10)

struct gpio_dt_spec led[] = {
        DT_FOREACH_PROP_ELEM_SEP(LED0_NODE, gpios,
                                 GPIO_DT_SPEC_GET_BY_IDX, (,))
};

TrafficLights_t traffic_light = NS_RED;

const uint32_t arglist = NUM_OF_ARGS;
char argv[NUM_OF_ARGS] = {0,};

/*
 * A build error on this line means your board is unsupported.
 * See the sample documentation for information on how to fix this.
 */

uint32_t lights_counter = 0U;
struct k_sem street_light_worker_thread;

LOG_MODULE_REGISTER(app, LOG_LEVEL_DBG);

void thread_lights_handler(void * arg1, void * arg2, void * arg3)
{
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);
    
    uint8_t * argptr = (uint8_t *)arg1;
    uint32_t * arglistptr = (uint32_t *)arg2;
    
    while(1)
    {
		k_sem_take(&street_light_worker_thread, K_FOREVER);
		if(argptr[0] >= 0U && argptr[0] < 5)
		{
			display_message_and_set_light(NS_RED);
			display_message_and_set_light(EW_YELLOW);
		}
		else if(argptr[0] >= 5U && argptr[0] < 35U)
		{
			display_message_and_set_light(NS_RED);
			display_message_and_set_light(EW_GREEN);
		}
		else if(argptr[0] >= 35U && argptr[0] < 40U)
		{
			display_message_and_set_light(NS_YELLOW);
			display_message_and_set_light(EW_RED);
		}
		else if(argptr[0] >= 40U && argptr[0] < 70U)
		{
			display_message_and_set_light(NS_GREEN);
			display_message_and_set_light(EW_RED);
		}
	}
}

void thread_timer_handler(void * arg1, void * arg2, void * arg3)
{
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);
    
	uint8_t * argptr = (uint8_t *)arg1;
    uint32_t * arglistptr = (uint32_t *)arg2;
	
	while(1)
	{
		if(argptr[0] > 70U)
		{
			argptr[0] = 0U;
		}

		if(argptr[0] == 0U || argptr[0] == 5U || argptr[0] == 35U || argptr[0] == 40U || argptr[0] == 70U)
		{
			k_sem_give(&street_light_worker_thread);
		}			
		argptr[0] = argptr[0] + 1U;
		k_msleep(SLEEP_TIME_MS);
	}
}

// statically create the threads and auto-start them
K_THREAD_DEFINE(
    thread_lights_id, 
    THREAD_LIGHTS_STACK_SIZE,
    thread_lights_handler,
    (void *)&argv[0], (void *)&arglist, NULL,
    THREAD_LIGHTS_PRIO,
    0,
    0
);

K_THREAD_DEFINE(
    thread_timer_id,
    THREAD_TIMER_STACK_SIZE,
    thread_timer_handler,
    (void *)&argv[0], (void *)&arglist, NULL,
    THREAD_TIMER_PRIO,
    0,
    0
);


int main(void)
{
	int ret;
	display_message_and_set_light(NS_RED);
	
	for(uint8_t idx = 0; idx < ARRAY_SIZE(led); idx++)
	{
		if (!gpio_is_ready_dt(&led[idx])) {
			LOG_ERR("GPIO driver uninitialized\n");
			return 0;
		}
		ret = gpio_pin_configure_dt(&led[idx], GPIO_OUTPUT_ACTIVE);
		if (ret < 0) {
			LOG_ERR("GPIO Ports unconfigured\n");
			return 0;
		}
	}
	
	if(k_sem_init(&street_light_worker_thread, 0, 1) != 0)
	{
		LOG_ERR("Semaphore Init failed!\n");
		return 0;
	}
	
	
	while (1) 
	{
		k_sleep(K_FOREVER);
	}
	return 0;
}
