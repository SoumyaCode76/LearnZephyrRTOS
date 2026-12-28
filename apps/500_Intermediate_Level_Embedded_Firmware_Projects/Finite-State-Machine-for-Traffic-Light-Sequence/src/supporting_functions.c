#include "supporting_functions.h"

LOG_MODULE_REGISTER(supp, LOG_LEVEL_DBG);

void display_message_and_set_light(TrafficLights_t light)
{
	for(uint8_t idx = 0; idx < ARRAY_SIZE(led); idx++)
	{
		// gpio_pin_set_dt(&led[idx], 0);
	}
	switch(light)
	{
		case NS_RED:
		{
			LOG_DBG("NS RED\n");
			// gpio_pin_set_dt(&led[3], 1);
		}
		break;
		case NS_YELLOW:
		{
			LOG_DBG("NS_YELLOW\n");
			// gpio_pin_set_dt(&led[2], 1);
		}
		break;
		case NS_GREEN:
		{
			LOG_DBG("NS_GREEN\n");
			// gpio_pin_set_dt(&led[3], 1);
			// gpio_pin_set_dt(&led[2], 1);
		}
		break;
		case EW_RED:
		{
			LOG_DBG("EW RED\n");
			// gpio_pin_set_dt(&led[3], 1);
			// gpio_pin_set_dt(&led[1], 1);
		}
		break;
		case EW_YELLOW:
		{
			LOG_DBG("EW YELLOW\n");
			// gpio_pin_set_dt(&led[2], 1);
			// gpio_pin_set_dt(&led[1], 1);
		}
		break;
		case EW_GREEN:
		{
			LOG_DBG("EW GREEN\n");
			// gpio_pin_set_dt(&led[3], 1);
			// gpio_pin_set_dt(&led[2], 1);
			// gpio_pin_set_dt(&led[1], 1);
		}
		break;
		default:
		{
			LOG_ERR("Invalid\n");
		}
	}
}
