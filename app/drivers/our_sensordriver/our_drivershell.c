#include <zephyr/shell/shell.h>
#include <zephyr/drivers/sensor.h>
#include "our_sensordriver.h"


static int cmd_driver_setInterval_handler( const struct shell *sh, int argc, char ** argv )
{
	shell_info(sh, "Hello from set Interval handlr \n");

	if ( argc < 3 )
	{
		shell_error(sh,"Not enough arguments %d ", argc);
		return -EFAULT;
	}

	uint32_t u32IntervalMs = ( uint32_t )atol( argv[2]  );
	if ( ( 0U < u32IntervalMs ) && ( 5001U > u32IntervalMs ) )
	{
		shell_info(sh,"Interval value is valid %u \n", u32IntervalMs );
	}
	else
	{
		shell_error(sh," Interval set val is OOB %u  \n", u32IntervalMs );
		return -EINVAL;
	}
	
	const struct device *dev = shell_device_get_binding( argv[1] );

	if ( !dev )
	{
		shell_error(sh,"Not a valid device %s ", argv[1]);
		return -EFAULT;
	}

	int ret = our_sensordriver_set_sample_interval( dev, u32IntervalMs );
	if ( 0U != ret )
	{
		shell_error(sh,"set_sample_interval failed, ret %d \n", ret );
		return -EFAULT;
	}
	else
	{
		shell_info(sh, "set interval oky %d...Interval %u \n", ret, u32IntervalMs );
	}

	u32IntervalMs = 0U;

 return 0;
}

static int cmd_driver_getInterval_handler( const struct shell *sh, int argc, char ** argv )
{
	shell_info(sh, "Hello from get Interval handlr \n");

	const struct device *dev = shell_device_get_binding( argv[1] );

	if ( !dev )
	{
		shell_error(sh,"Not a valid device %s ", argv[1]);
		return -EFAULT;
	}
	else
	{
		uint32_t get_intervalms = 0U;
		int ret = our_sensordriver_get_sample_interval( dev, &get_intervalms );
		if ( !ret )
		{
			shell_info(sh,"set interval %dms", get_intervalms);
		}
		else
		{
			shell_error(sh,"Shell Get sample error %d ", ret);
			return -EFAULT;
		}
	}
	return 0;
}

static int cmd_driverinfo_handler( const struct shell *sh, int argc, char ** argv )
{
	shell_info(sh, "Hello from subcommand-channel_INFO handlr \n");
		
	const struct device *dev = shell_device_get_binding( argv[1] );

	if ( !dev )
	{
		shell_error(sh,"Not a valid device %s ", argv[1]);
		return -EFAULT;
	}
	shell_info(sh, "name=%s initialized=%d init_res=%d\n",
       				dev->name,
       				(int)dev->state->initialized,
       				(int)dev->state->init_res);

	return 0;
}


static int cmd_channel_fetch_handler( const struct shell * sh, int argc, char ** argv )
{
	shell_info(sh, "Hello from subcommand-channel_fetch handlr");

	const struct device *dev = shell_device_get_binding( argv[1] );
	
	if ( !dev )
	{
		shell_error(sh,"Not a valid device %s ", argv[1]);
		return -EFAULT;
	}

	int ret = sensor_sample_fetch_chan( dev, SENSOR_CHAN_LIGHT );
	if( 0 != ret )
	{
		shell_error(sh," sensor_channel_fetch failed %d ", ret );
		return -EFAULT;
	}
	else
	{
		shell_info(sh," success sensor channel fetch %d\n", ret );
	}
	
	return 0;
}


static int cmd_channel_get_handler( const struct shell * sh, int argc, char ** argv )
{
	shell_info(sh, "Hello from subcommand-channel_get handlr");

	const struct device *dev = shell_device_get_binding( argv[1] );
	
	if ( !dev )
	{
		shell_error(sh,"Not a valid device %s ", argv[1]);
		return -EFAULT;
	}

	struct sensor_value val;
	int ret = sensor_channel_get( dev, SENSOR_CHAN_LIGHT, &val );
	if( 0 != ret )
	{
		shell_error(sh," sensor_channel_get failed %d ", ret );
		return -EFAULT;
	}
	else
	{
		shell_info(sh,"get val1 %d val2 %d \n", val.val1, val.val2 );
	}
	
	return 0;
}


SHELL_STATIC_SUBCMD_SET_CREATE( our_driver_subcmds,
	SHELL_CMD_ARG( channel_get, NULL, "Get channel of our driver", cmd_channel_get_handler, 2, 0),
	SHELL_CMD_ARG( channel_fetch, NULL, "Fetch channel of our driver", cmd_channel_fetch_handler, 2, 0),
	SHELL_CMD_ARG( ourdriver_info, NULL, "our driver details", cmd_driverinfo_handler, 2, 0),
	SHELL_CMD_ARG( ourdriver_setInterval, NULL, "set the time interval", cmd_driver_setInterval_handler, 3, 0),
	SHELL_CMD_ARG( ourdriver_getInterval, NULL, "get the time interval", cmd_driver_getInterval_handler, 2, 0),
	SHELL_SUBCMD_SET_END,
);





SHELL_CMD_REGISTER( ourdriver, &our_driver_subcmds, "ourdriver <cmd> ", NULL);
