#include <zephyr/logging/log.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/gpio.h>

#include "our_sensordriver.h"

#define DT_DRV_COMPAT our_sensordriver
// #define LED_SENSOR_NODE DT_PATH(our_sensordriver)
#define LED_SENSOR_NODE  DT_NODELABEL(our_sensordriver0)
// #define LED_SENSOR_NODE  DT_NODELABEL(our_sensordriver0)
LOG_MODULE_REGISTER(our_sensordriver, LOG_LEVEL_INF );

struct our_sensordriver_data
{
    uint32_t sample_interval_ms;
    struct k_mutex lock;
};

struct our_sensordriver_data led_data;


struct our_sensor_led_cfg{
	struct gpio_dt_spec gpio_led_cfg;
};
// static const struct gpio_dt_spec gpio_led_config = GPIO_DT_SPEC_GET(LED_SENSOR_NODE,gpios);
// static const struct gpio_dt_spec our_sensordriver_cfg = GPIO_DT_SPEC_GET(DT_NODELABEL(our_sensordriver0),gpios);

//need to set the config struct before calling any other func
//else calling the device fucntion will result in hard fault


static const struct our_sensor_led_cfg led_config =
{
	.gpio_led_cfg = GPIO_DT_SPEC_GET_BY_IDX( LED_SENSOR_NODE, 
											 gpios, 0),
};

int our_sensordriver_set_sample_interval(
    const struct device *dev,
    uint32_t interval_ms)
{
    struct our_sensordriver_data *data;

    if (dev == NULL)
    {
        return -EINVAL;
    }

    if (!device_is_ready(dev))
    {
        return -ENODEV;
    }

    if ((interval_ms < 100U) || (interval_ms > 5000U))
    {
        return -EINVAL;
    }

    data = dev->data;

    k_mutex_lock(&data->lock, K_FOREVER);

    data->sample_interval_ms = interval_ms;

    k_mutex_unlock(&data->lock);

    return 0;
}

int our_sensordriver_get_sample_interval(
    const struct device *dev,
    uint32_t *interval_ms)
{
    struct our_sensordriver_data *data;

    if ((dev == NULL) || (interval_ms == NULL))
    {
        return -EINVAL;
    }

    if (!device_is_ready(dev))
    {
        return -ENODEV;
    }

    data = dev->data;

    k_mutex_lock(&data->lock, K_FOREVER);

    *interval_ms = data->sample_interval_ms;

    k_mutex_unlock(&data->lock);

    return 0;
}

static int our_sensordriver_channel_get( const struct device *dev,
										 enum sensor_channel chan,
										struct sensor_value *val )
{
	//LOG_INF("Hello From Channel Get , channel %d", chan );
	const struct our_sensor_led_cfg * led_cfg = dev->config;
	
	int ret = gpio_pin_get_dt ( &led_cfg->gpio_led_cfg );
	val->val1 = ret;
	
	if ( !ret )
	{
		// printk("LED OFF \n ");
	}
	else
	{
		// printk("LED ON \n");

		if ( gpio_pin_set_dt( &led_cfg->gpio_led_cfg, 0 ) )
		{
			
			// printk("sensor driver channel get failed \n");
			return 1;
		}
		else
		{
			val->val2 = 0;
			// printk(" LED Set OFF \n");
		}
	
	}

 return 0;
}									

static int our_sensordriver_channel_fetch(const struct device *dev,
				     enum sensor_channel chan)
{

	const struct our_sensor_led_cfg * led_cfg = dev->config;

	if ( gpio_pin_set_dt( &led_cfg->gpio_led_cfg, 1 ) )
	{
		printk("sensor driver fetch failed \n");
		return 1;
	}
	else
	{
		// printk("sensor driver fetch success \n");
	}
	
	return 0;
}

static DEVICE_API( sensor, api_lect5_tut ) = {
	.channel_get = our_sensordriver_channel_get,
	.sample_fetch = our_sensordriver_channel_fetch
};

static int init ( const struct device *dev )
{
	LOG_INF("Entering Our sensor Device Driver  \n");

	const struct our_sensor_led_cfg * led_cfg = dev->config;
	
	// printk("led port=%p name=%s ready=%d, pin=%d\n",
    //    (const void *)led_cfg->gpio_led_cfg.port,
    //    led_cfg->gpio_led_cfg.port ? led_cfg->gpio_led_cfg.port->name : "NULL",
    //    led_cfg->gpio_led_cfg.port ? device_is_ready(led_cfg->gpio_led_cfg.port) : 0,
	//    led_cfg->gpio_led_cfg.pin );

	// const struct our_sensor_led_cfg * led_cfg = dev->config;

	if ( !gpio_is_ready_dt( &led_cfg->gpio_led_cfg ) )
	{
		const struct device *ldev = led_cfg->gpio_led_cfg.port;

		// printk("name=%s initialized=%d init_res=%d\n",
       				// ldev->name,
       				// (int)ldev->state->initialized,
       				// (int)ldev->state->init_res);
		// printk("Device failed to initialize \n");
		return 1;
	}
	else
	{
		const struct device *ldev = led_cfg->gpio_led_cfg.port;

		// printk("name=%s initialized=%d init_res=%d\n",
       				// ldev->name,
       				// (int)ldev->state->initialized,
       				// (int)ldev->state->init_res);
		// printk("Device initialized \n");
		// LOG_INF(" Device Driver Init Step1 Success  \n");
	}

	if( !gpio_pin_configure_dt( &led_cfg->gpio_led_cfg, GPIO_OUTPUT_ACTIVE) )
	{
		// printk("LED Configuration SUCCESS \n");
	}
	else
	{
		// LOG_INF(" Device Driver Init Step2 FAILED  \n");
		return 1;
	}

	if ( !gpio_pin_set_dt( &led_cfg->gpio_led_cfg, 0 ) )
	{
		// printk("LED Initialization SUCCESS \n");		
	}
	else
	{
		// LOG_INF(" Device Driver Init Step3 FAILED  \n");
		return 1;
	}

 return 0;
}

// DEVICE_DT_INST_DEFINE( 0, init, NULL, NULL, &led_config, POST_KERNEL, 80, &api_lect5_tut)
DEVICE_DT_INST_DEFINE( 0, init, NULL, &led_data, &led_config, POST_KERNEL, 80, &api_lect5_tut)
