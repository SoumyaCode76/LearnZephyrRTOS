#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

// DT indices must be compile-time literals, so build the array at
// preprocessing time with DT_FOREACH_PROP_ELEM instead of a runtime loop.

LOG_MODULE_REGISTER(nordic_course_threads_1, LOG_LEVEL_DBG);

#define LED_DEVICE_GET(node_id, prop, idx)          DEVICE_DT_GET_BY_IDX(node_id, prop, idx),
#define LED_PIN_GET(node_id, prop, idx)             DT_PHA_BY_IDX(node_id, prop, idx, pin),
#define LED_PIN_FLAG_GET(node_id, prop, idx)        DT_PHA_BY_IDX(node_id, prop, idx, flags),

const struct device* external_leds[] = {
    DT_FOREACH_PROP_ELEM(DT_ALIAS(user_leds), gpios, LED_DEVICE_GET)
};

const uint8_t external_led_pin[] = {
    DT_FOREACH_PROP_ELEM(DT_ALIAS(user_leds), gpios, LED_PIN_GET)
};

const uint8_t external_led_pin_flags[] = {
    DT_FOREACH_PROP_ELEM(DT_ALIAS(user_leds), gpios, LED_PIN_FLAG_GET)
};

#define NUM_OF_LEDS ARRAY_SIZE(external_leds)

// Static thread configuration
#define STACKSIZE       (256)
#define THREAD0_PRIO    (15)
#define THREAD1_PRIO    (15)
#define THREAD2_PRIO    (15)
#define WORKQ_PRIO      (20)

static inline void emulate_work()
{
	for(volatile int count_out = 0; count_out < 1000; count_out++)
	{
		k_msleep(1);
	}

}

void thread0_handler_fcn(void* p1, void* p2, void* p3)
{
    uint64_t time_stamp;
    int64_t delta_time;

    while (1) {
	LOG_DBG("thread0 started\n");
	emulate_work();
	LOG_DBG("thread0 first work done\n");
	emulate_work();
	 LOG_DBG("thread0 second work done\n");
	LOG_DBG("thread0 ended\n");
    }   
}
void thread1_handler_fcn(void* p1, void* p2, void* p3)
{
    uint64_t time_stamp;
    int64_t delta_time;

    while (1) {
	LOG_DBG("thread1 started\n");
	emulate_work();
	LOG_DBG("thread1 ended\n");
    }	
}

void thread2_handler_fcn(void* p1, void* p2, void* p3)
{
    while(true)
    {
	LOG_DBG("thread2 started\n");
	emulate_work();
	emulate_work();
	emulate_work();
	LOG_DBG("thread2 ended\n");
    }
}

const k_thread_entry_t thread0_handler = thread0_handler_fcn;
const k_thread_entry_t thread1_handler = thread1_handler_fcn;
const k_thread_entry_t thread2_handler = thread2_handler_fcn;

K_THREAD_DEFINE(thread0_id, STACKSIZE, thread0_handler, NULL, NULL, NULL, THREAD0_PRIO, 0, 0);
K_THREAD_DEFINE(thread1_id, STACKSIZE, thread1_handler, NULL, NULL, NULL, THREAD1_PRIO, 0, 0);
K_THREAD_DEFINE(thread2_id, STACKSIZE, thread2_handler, NULL, NULL, NULL, THREAD2_PRIO, 0, 0);

int main(void)
{
    for(uint8_t ix = 0; ix < NUM_OF_LEDS; ix++)
    {
        if((device_is_ready(external_leds[ix]) == false))
        {
            printk("Device at %p not ready. Exiting thread!\n", external_leds[ix]);
            break;
        }
        if(gpio_pin_configure(external_leds[ix], external_led_pin[ix], GPIO_OUTPUT) < 0)
        {
            printk("Pin configuration failed. Exiting...\n");
            break;
        }
    }

    while(1)
    {
        k_sleep(K_FOREVER);
    }
    return 0;
}
