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

/* 1000 msec = 1 sec */
#define SLEEP_TIME_MS   1000

/* The devicetree node identifier for the "led0" alias. */
#define LED0_NODE DT_ALIAS(user_leds)

#define THREAD_1_STACK_SIZE (1536U)
#define THREAD_2_STACK_SIZE (1536U)

#define THREAD_1_PRIORITY 4
#define THREAD_2_PRIORITY 4

/*
 * A build error on this line means your board is unsupported.
 * See the sample documentation for information on how to fix this.
 */
struct gpio_dt_spec led[] = {
        DT_FOREACH_PROP_ELEM_SEP(LED0_NODE, gpios,
                                 GPIO_DT_SPEC_GET_BY_IDX, (,))
};

struct k_mutex led_locks[4] = {0,};

bool led_state[8] = {true, true, true, true,};

LOG_MODULE_REGISTER(app, LOG_LEVEL_DBG);

void acquire_mutex(struct k_mutex * const lock, k_timeout_t timeout)
{
	switch(k_mutex_lock(lock, timeout))
	{
		case -EBUSY:
		{
			LOG_DBG("This thing is already locked! Get lost!\n");
		}
		break;
		case -EAGAIN:
		{
			LOG_DBG("Screw this resource! Can't wait any longer!\n");
		}
		break;
		case 0:
		{
			LOG_DBG("Lock got locked! Enjoy while it lasts!\n");
		}
		break;
	}	
}

void release_mutex(struct k_mutex * const lock)
{
	switch(k_mutex_unlock(lock))
	{
		case -EPERM:
		{
			LOG_DBG("This thread doesn't OWN it! Aaargghh!\n");
		}
		break;
		case -EINVAL:
		{
			LOG_DBG("This key is already free! Chill bro!\n");
		}
		break;
		case 0:
		{
			LOG_DBG("Lock unlocked! You freed it!\n");
		}
		break;
	}	
}
void thread1_handler(void * arg1, void * arg2, void * arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);
	
	static uint8_t led_idx = 1;
	static int8_t ret;
	while(1)
	{
		if(gpio_is_ready_dt(&led[led_idx - 1]) == false)
		{
			LOG_DBG("LED %d is not initialized yet", (led_idx - 1));
			goto thread1_handler_sleep;
		}	
		acquire_mutex(&led_locks[led_idx - 1], K_FOREVER);
		ret = gpio_pin_toggle_dt(&led[led_idx - 1]);
		release_mutex(&led_locks[led_idx - 1]);
		if (ret < 0) {
			goto thread1_handler_sleep;
		}	
		switch(led_idx)
		{
			case 1:
			{
				led_state[led_idx - 1] = !led_state[led_idx - 1];
				LOG_DBG("[%s] LED %d state: %s\n", __func__, (led_idx), led_state[led_idx - 1] ? "ON" : "OFF");
    				 led_idx = 3;
    		}
    		break;
    		case 3:
    		{
				led_state[led_idx - 1] = !led_state[led_idx - 1];
				LOG_DBG("[%s] LED %d state: %s\n", __func__, (led_idx), led_state[led_idx - 1] ? "ON" : "OFF");
   				 led_idx = 1;
   			}
   			break;    			
		}
thread1_handler_sleep:		k_msleep(SLEEP_TIME_MS);
	}
}

void thread2_handler(void * arg1, void * arg2, void * arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);
	
	static uint8_t led_idx = 2;
	static int8_t ret;
	while(1)
	{
		if(gpio_is_ready_dt(&led[led_idx - 1]) == false)
		{
			LOG_DBG("LED %d is not initialized yet", (led_idx - 1));
			goto thread2_handler_sleep;
		}
		acquire_mutex(&led_locks[led_idx - 1], K_FOREVER);
		ret = gpio_pin_toggle_dt(&led[led_idx - 1]);
		release_mutex(&led_locks[led_idx - 1]);		
		if(ret < 0)
		{
			goto thread2_handler_sleep;
		}
		switch(led_idx)
		{
			case 2:
			{
				led_state[led_idx - 1] = !led_state[led_idx - 1];
				LOG_DBG("[%s] LED %d state: %s\n", __func__, (led_idx), led_state[led_idx - 1] ? "ON" : "OFF");
    				led_idx = 4;
    			}
    			break;
    			case 4:
    			{
				led_state[led_idx - 1] = !led_state[led_idx - 1];
				LOG_DBG("[%s] LED %d state: %s\n", __func__, (led_idx), led_state[led_idx - 1] ? "ON" : "OFF");
    				led_idx = 2;
    			}
    			break;    			
		}
		
thread2_handler_sleep:		k_msleep(SLEEP_TIME_MS);
	}
}

// statically create the threads and auto-start them
K_THREAD_DEFINE(
    thread_1_id, 
    THREAD_1_STACK_SIZE,
    thread1_handler,
    NULL, NULL, NULL,
    THREAD_1_PRIORITY,
    0,
    0
);

K_THREAD_DEFINE(
    thread_2_id,
    THREAD_2_STACK_SIZE,
    thread2_handler,
    NULL, NULL, NULL,
    THREAD_2_PRIORITY,
    0,
    0
);


int main(void)
{
	int ret;

	k_sched_lock();
	
	for(uint8_t idx = 0; idx < sizeof(led)/sizeof(led[0]); idx++)
	{
		if (!gpio_is_ready_dt(&led[idx])) {
			return 0;
		}
		ret = gpio_pin_configure_dt(&led[idx], GPIO_OUTPUT_ACTIVE);
		if (ret < 0) {
			return 0;
		}
	}
	
	for(uint8_t idx = 0; idx < sizeof(led_locks)/sizeof(led_locks[0]); idx++)
	{
		if(k_mutex_init(&led_locks[idx]) != 0U)
		{
			printk("Mutex initialization failed. Exiting...\n");
			return 0;
		}
	}
	
	k_sched_unlock();
	
	while (1) 
	{
		for(uint8_t idx = 0; idx < sizeof(led)/sizeof(led[0]); idx++)
		{
			if( (idx & 0x1) )
			{
				//continue;
			}
			acquire_mutex(&led_locks[idx], K_FOREVER);
			ret = gpio_pin_toggle_dt(&led[idx]);
			release_mutex(&led_locks[idx]);
			if (ret < 0) {
				goto main_thread_sleep;
			}
			led_state[idx] = !led_state[idx];
			// printf("LED state: %s\n", led_state ? "ON" : "OFF");
			LOG_DBG("[%s] LED %d state: %s\n", __func__, (idx + 1), led_state[idx] ? "ON" : "OFF");
main_thread_sleep:			k_msleep(SLEEP_TIME_MS / 2);
		}
	}
	return 0;
}
