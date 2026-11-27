#ifndef OUR_SENSORDRIVER_H
#define OUR_SENSORDRIVER_H

#include <zephyr/device.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set the driver's sample interval.
 *
 * @param dev Pointer to the driver device instance.
 * @param interval_ms New sample interval in milliseconds.
 *
 * @return 0 on success.
 * @return Negative errno on failure.
 */
int our_sensordriver_set_sample_interval(
    const struct device *dev,
    uint32_t interval_ms);

/**
 * @brief Get the driver's current sample interval.
 *
 * @param dev Pointer to the driver device instance.
 * @param interval_ms Pointer to store the current interval.
 *
 * @return 0 on success.
 * @return Negative errno on failure.
 */
int our_sensordriver_get_sample_interval(
    const struct device *dev,
    uint32_t *interval_ms);

#ifdef __cplusplus
}
#endif

#endif /* OUR_SENSORDRIVER_H */