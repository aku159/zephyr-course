#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/sensor.h>

#include "our_sensordriver.h"

//#define SLEEP_TIME_MS 1000
#define SLEEP_TIME_MS CONFIG_APP_HEARTBEAT_PERIOD_MS

/* The devicetree node identifier for the "led0" alias. */
//#define LED_NODE DT_ALIAS(led0)
// #define LED_NODE DT_ALIAS(app_led)

// static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_NODE, gpios);

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

const struct device *dev_driver = DEVICE_DT_GET(DT_NODELABEL(our_sensordriver0));

static struct sensor_value val;
static uint32_t u32LedTimeOut = 0U;

namespace{
    void test(){
        // const struct device *dev_driver = DEVICE_DT_GET(DT_NODELABEL(our_sensordriver0));
        // struct sensor_value val;
        auto ret = sensor_channel_get(dev_driver, 
                                                SENSOR_CHAN_AMBIENT_TEMP, &val);
        
        LOG_INF("channel ret: %d ", ret);                                                
    }
}

int main(void)
{
    // test();
    bool led_state = true;
    struct sensor_value app_val;
    uint32_t interval_ms = 0U;
    app_val.val1 = 0;
    app_val.val2 = 0;
    u32LedTimeOut = 0U;
    // if (!gpio_is_ready_dt(&led)) return 0;

    if( !device_is_ready(dev_driver) )
    {
        printk("APP dev driver call failed \n");
    }
    else
    {
        printk("LED Sensor Ready \n");
    }
    // if (gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE) < 0) return 0;

        /* Read initial runtime parameter */
    int ret = our_sensordriver_get_sample_interval(
        dev_driver,
        &interval_ms);

    if (ret != 0)
    {
        printk("Getter failed: %d\n", ret);
        return ret;
    }
    else
    {
        printk("Initial interval: %u ms\n",
           (unsigned int)interval_ms);
    }

    while (1) {
        //if (gpio_pin_toggle_dt(&led) < 0) return 0;
        sensor_sample_fetch(dev_driver);
        
        led_state = 1;
        LOG_INF("LED state: %s", led_state ? "ON" : "OFF");
        k_msleep(SLEEP_TIME_MS);
        (void)sensor_channel_get( dev_driver, SENSOR_CHAN_LIGHT, &app_val );
        led_state = !led_state;
        LOG_INF("LED state: %s", led_state ? "ON" : "OFF");
        

        u32LedTimeOut++;

        if( 10 == u32LedTimeOut  )
        {
            u32LedTimeOut = 0U;
        }
        else
        {
            uint32_t  u32SetTimeOut = 500U * u32LedTimeOut;

            ret = our_sensordriver_set_sample_interval( dev_driver,
                                                        u32SetTimeOut );

            if (ret != 0)
            {
                // printk("Setter failed: %d\n", ret);
                return ret;
            }
            else
            {
                // printk("Setter Success : %d\n", ret);

                interval_ms = 0U;
                ret = our_sensordriver_get_sample_interval(
                                                        dev_driver,
                                                        &interval_ms);

                if (ret != 0)
                {
                    // printk("Getter failed: %d\n", ret);
                    return ret;
                }
                else
                {
                    // printk("Getter Success : interval: %u ms\n",
                                    // (unsigned int)interval_ms);
                }
            } 

        }

        k_msleep(interval_ms);
        // k_msleep(SLEEP_TIME_MS);
    }
    return 0;
}
