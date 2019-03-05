/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PLAT_TEST_H__
#define __TFM_PLAT_TEST_H__

/**
 * \brief Busy wait until the user presses a specific button
 */
void tfm_plat_test_wait_user_button_pressed(void);

/**
 * \brief Busy wait until the user releases a specific button
 */
void tfm_plat_test_wait_user_button_released(void);

/**
 * \brief Get the status of the LEDs used by tests
 *
 * \return Returns the current status of LEDs
 */
uint32_t tfm_plat_test_get_led_status(void);

/**
 * \brief Sets the status of the LEDs used by tests
 *
 * \param[in]  status  The status to be set
 */
void tfm_plat_test_set_led_status(uint32_t status);

/**
 * \brief Get the mask of the LEDs used for testing
 *
 * \return Returns the mask of the LEDs used for testing
 */
uint32_t tfm_plat_test_get_userled_mask(void);

/**
 * \brief Initialise secure timer used for the tests
 */
void tfm_plat_test_secure_timer_init(void);

/**
 * \brief Check whether the secure timer for the test is initialised
 *
 * \return Returns whether the timer for the test is initialised
 */
int32_t tfm_plat_test_secure_timer_is_initialized(void);

/**
 * \brief Enable secure timer used for the tests
 */
void tfm_plat_test_secure_timer_enable(void);

/**
 * \brief Disable secure timer used for the tests
 */
void tfm_plat_test_secure_timer_disable(void);

/**
 * \brief Set reload value for the secure timer used for the tests
 */
void tfm_plat_test_secure_timer_set_reload_value(void);

/**
 * \brief Enable interrupt for the secure timer used for the tests
 */
void tfm_plat_test_secure_timer_enable_interrupt(void);

/**
 * \brief Disable interrupt for the secure timer used for the tests
 */
void tfm_plat_test_secure_timer_disable_interrupt(void);

/**
 * \brief Clear interrupt for the secure timer used for the tests
 */

void tfm_plat_test_secure_timer_clear_interrupt(void);

/**
 * \brief Initialise non-secure timer used for the tests
 */
void tfm_plat_test_non_secure_timer_init(void);

/**
 * \brief Check whether the non-secure timer for the test is initialised
 *
 * \return Returns whether the timer for the test is initialised
 */
int32_t tfm_plat_test_non_secure_timer_is_initialized(void);

/**
 * \brief Enable non-secure timer used for the tests
 */
void tfm_plat_test_non_secure_timer_enable(void);

/**
 * \brief Disable non-secure timer used for the tests
 */
void tfm_plat_test_non_secure_timer_disable(void);

/**
 * \brief Set reload value for the non-secure timer used for the tests
 */
void tfm_plat_test_non_secure_timer_set_reload_value(void);

/**
 * \brief Enable interrupt for the non-secure timer used for the tests
 */
void tfm_plat_test_non_secure_timer_enable_interrupt(void);

/**
 * \brief Disable interrupt for the non-secure timer used for the tests
 */
void tfm_plat_test_non_secure_timer_disable_interrupt(void);

/**
 * \brief Clear interrupt for the non-secure timer used for the tests
 */
void tfm_plat_test_non_secure_timer_clear_interrupt(void);

#endif /* __TFM_PLAT_TEST_H__ */
