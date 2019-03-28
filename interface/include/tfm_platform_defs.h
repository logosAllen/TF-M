/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PLATFORM_DEFS__
#define __TFM_PLATFORM_DEFS__

#include <stdint.h>
#include <limits.h>

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \enum tfm_pin_service_type_t
 *
 * \brief Pin service types (supported types may vary based on the platform)
 */
enum tfm_pin_service_type_t {
    TFM_PIN_SERVICE_TYPE_SET_ALTFUNC     = 0,   /*!< Set alternate function type */
    TFM_PIN_SERVICE_TYPE_SET_DEFAULT_IN,        /*!< Set default in function type */
    TFM_PIN_SERVICE_TYPE_SET_PIN_MODE,          /*!< Set pin mode function type */
    TFM_PIN_SERVICE_TYPE_MAX = INT_MAX          /*!< Max to force enum max size */
};

/*!
 * \struct tfm_pin_service_args_t
 *
 * \brief Argument list for each platform pin service
 */
struct tfm_pin_service_args_t {
    enum tfm_pin_service_type_t type;
    union {
        struct set_altfunc { /*!< TFM_PIN_SERVICE_TYPE_SET_ALTFUNC */
            uint32_t alt_func;
            uint64_t pin_mask;
        } set_altfunc;
        struct set_default_in { /*!< TFM_PIN_SERVICE_TYPE_SET_DEFAULT_IN */
            uint32_t alt_func;
            uint32_t pin_value;
            bool default_in_value;
        } set_default_in;
        struct set_pin_mode { /*!< TFM_PIN_SERVICE_TYPE_SET_PIN_MODE */
            uint64_t pin_mask;
            uint32_t pin_mode;
        } set_pin_mode;
    } u;
};

/*!
 * \enum tfm_gpio_service_type_t
 *
 * \brief GPIO service types (supported types may vary based on the platform)
 */
enum tfm_gpio_service_type_t {
    TFM_GPIO_SERVICE_TYPE_INIT = 0,          /*!< Init */
    TFM_GPIO_SERVICE_TYPE_PIN_CONFIG,        /*!< Pin config */
    TFM_GPIO_SERVICE_TYPE_PIN_WRITE,         /*!< Pin write */
    TFM_GPIO_SERVICE_TYPE_PIN_READ,          /*!< Pin read */
    TFM_GPIO_SERVICE_TYPE_MAX = INT_MAX      /*!< Max to force enum max size */
};

/*!
 * \struct tfm_gpio_service_args_t
 *
 * \brief Argument list for each platform GPIO service
 */
struct tfm_gpio_service_args_t {
    enum tfm_gpio_service_type_t type;
    union {
        struct pin_config_args { /*!< TFM_GPIO_SERVICE_TYPE_PIN_CONFIG */
            uint32_t pin_num;
            uint32_t direction;
            uint32_t altfunc_flags;
        } pin_config;
        struct pin_write_args { /*!< TFM_GPIO_SERVICE_TYPE_PIN_WRITE */
            uint32_t pin_num;
            uint32_t value;
        } pin_write;
        struct pin_read_args { /*!< TFM_GPIO_SERVICE_TYPE_PIN_READ */
            uint32_t pin_num;
        } pin_read;
    } u;
};

/*!
 * \struct tfm_gpio_service_out_t
 *
 * \brief Output list for each platform GPIO service
 */
struct tfm_gpio_service_out_t {
    enum tfm_gpio_service_type_t type;
    union {
        struct result_only { /*!< Generic to result only methods */
            uint32_t result;
        } result_only;
        struct pin_read { /*!< TFM_GPIO_SERVICE_TYPE_PIN_READ */
            uint32_t data;
            uint32_t result;
        } pin_read;
    } u;
};

#ifdef __cplusplus
}
#endif

#endif /* __TFM_PLATFORM_DEFS__ */
