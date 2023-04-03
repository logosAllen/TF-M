/*
 * Copyright (c) 2023 Arm Limited
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "mhu.h"
#include "mhu_v3_x.h"

#include <stdint.h>
#include <string.h>

#define MHU3_OUTBAND_BUF_HEADER_SIZE (0x4UL)

#ifndef ALIGN_UP
#define ALIGN_UP(num, align)    (((num) + ((align) - 1)) & ~((align) - 1))
#endif

/*
 * MHUv3 Wrapper utility macros
 */
#define IS_ALIGNED(val, align) (val == ALIGN_UP(val, align))

/* MHUv3 driver error to MHUv3 wrapper error mapping */
static enum mhu_error_t error_mapping_to_mhu_error_t(
    enum mhu_v3_x_error_t err)
{
    switch (err) {
    case MHU_V_3_X_ERR_NONE:
        return MHU_ERR_NONE;

    case MHU_V_3_X_ERR_NOT_INIT:
        return MHU_ERR_NOT_INIT;

    case MHU_V_3_X_ERR_UNSUPPORTED_VERSION:
        return MHU_ERR_UNSUPPORTED_VERSION;

    case MHU_V_3_X_ERR_UNSUPPORTED:
        return MHU_ERR_UNSUPPORTED;

    case MHU_V_3_X_ERR_INVALID_PARAM:
        return MHU_ERR_INVALID_ARG;

    default:
        return MHU_ERR_GENERAL;
    }
}

enum mhu_error_t signal_and_wait_for_clear(
       void* mhu_sender_dev, uint32_t value)
{
    enum mhu_v3_x_error_t err;
    struct mhu_v3_x_dev_t *dev;
    uint8_t num_channels;
    uint32_t read_val;

    dev = ((struct mhu_v3_x_wrapper_dev_t *)mhu_sender_dev)->mhu_v3_x_dev;

    if (dev == NULL || dev->base == 0) {
        return MHU_ERR_INVALID_ARG;
    }

    err = mhu_v3_x_get_num_channel_implemented(dev, MHU_V3_X_CHANNEL_TYPE_DBCH,
            &num_channels);
    if (err != MHU_V_3_X_ERR_NONE) {
        return error_mapping_to_mhu_error_t(err);
    }

    /* Wait for any pending acknowledgement from transmitter side */
    do {
        err = mhu_v3_x_doorbell_read(dev, num_channels - 1, &read_val);
        if (err != MHU_V_3_X_ERR_NONE) {
            return error_mapping_to_mhu_error_t(err);
        }
    } while ((read_val & value) == value);

    /* Use the last channel to trigger the doorbell */
    err = mhu_v3_x_doorbell_write(dev, num_channels - 1, value);
    if (err != MHU_V_3_X_ERR_NONE) {
        return error_mapping_to_mhu_error_t(err);
    }

    /* Wait until transmitter side acknowledges the transfer */
    do {
        err = mhu_v3_x_doorbell_read(dev, num_channels - 1, &read_val);
        if (err != MHU_V_3_X_ERR_NONE) {
            return error_mapping_to_mhu_error_t(err);
        }
    } while ((read_val & value) == value);

    return error_mapping_to_mhu_error_t(MHU_V_3_X_ERR_NONE);
}

enum mhu_error_t wait_for_signal_and_clear (
    void* mhu_receiver_dev, uint32_t value)
{
    enum mhu_v3_x_error_t err;
    struct mhu_v3_x_dev_t *dev;
    uint8_t num_channels;
    uint32_t read_val;

    dev = ((struct mhu_v3_x_wrapper_dev_t *)mhu_receiver_dev)->mhu_v3_x_dev;

    if (dev == NULL || dev->base == 0) {
        return MHU_ERR_INVALID_ARG;
    }

    err = mhu_v3_x_get_num_channel_implemented(dev, MHU_V3_X_CHANNEL_TYPE_DBCH,
            &num_channels);
    if (err != MHU_V_3_X_ERR_NONE) {
        return error_mapping_to_mhu_error_t(err);
    }

    /* Wait on status register for transmitter side to send data */
    do {
        err = mhu_v3_x_doorbell_read(dev, num_channels - 1, &read_val);
        if (err != MHU_V_3_X_ERR_NONE) {
            return error_mapping_to_mhu_error_t(err);
        }
    } while ((read_val & value) != value);

    /* Acknowledge the transfer and clear the doorbell register */
    err = mhu_v3_x_doorbell_clear(dev, num_channels - 1, value);
    if (err != MHU_V_3_X_ERR_NONE) {
        return error_mapping_to_mhu_error_t(err);
    }

    return error_mapping_to_mhu_error_t(MHU_V_3_X_ERR_NONE);
}

static enum mhu_error_t validate_buffer_params(
        struct mhu_v3_x_wrapper_dev_t *wrapper_dev, uintptr_t buf_addr,
        size_t buf_size)
{
    size_t max_msg_sz =
        wrapper_dev->mhu_outband_buf_sz - MHU3_OUTBAND_BUF_HEADER_SIZE;
    if ((buf_addr == 0) || (!IS_ALIGNED(buf_addr, 4)) ||
        buf_size > max_msg_sz) {
        return MHU_ERR_INVALID_ARG;
    }

    return MHU_ERR_NONE;
}

enum mhu_error_t mhu_init_sender(void *mhu_sender_dev)
{
    enum mhu_v3_x_error_t err;
    struct mhu_v3_x_dev_t *dev;
    uint8_t num_ch;
    uint32_t ch;

    if (mhu_sender_dev == NULL) {
        return MHU_ERR_INVALID_ARG;
    }

    dev = ((struct mhu_v3_x_wrapper_dev_t *)mhu_sender_dev)->mhu_v3_x_dev;

    if (dev == NULL || dev->base == 0) {
        return MHU_ERR_INVALID_ARG;
    }

    /* Initialize MHUv3 */
    err = mhu_v3_x_driver_init(dev);
    if (err != MHU_V_3_X_ERR_NONE) {
        return error_mapping_to_mhu_error_t(err);
    }

    /* Read the number of doorbell channels implemented in the MHU */
    err = mhu_v3_x_get_num_channel_implemented(
        dev, MHU_V3_X_CHANNEL_TYPE_DBCH, &num_ch);
    if (err != MHU_V_3_X_ERR_NONE) {
        return error_mapping_to_mhu_error_t(err);
    } else if (num_ch == 0) {
        /* This wrapper requires at least 1 channel to be implemented */
        return MHU_ERR_UNSUPPORTED;
    }

    /*
     * The sender polls the postbox doorbell channel window status register to
     * get notified about successful transfer. So, disable the doorbell
     * channel's contribution to postbox combined interrupt.
     *
     * Also, clear and disable the postbox doorbell channel transfer acknowledge
     * interrupt.
     */
    for (ch = 0; ch < num_ch; ++ch) {
        err = mhu_v3_x_channel_interrupt_disable(
            dev, ch, MHU_V3_X_CHANNEL_TYPE_DBCH);
        if (err != MHU_V_3_X_ERR_NONE) {
            return error_mapping_to_mhu_error_t(err);
        }
    }

    return MHU_ERR_NONE;
}

enum mhu_error_t mhu_init_receiver(void *mhu_receiver_dev)
{
    enum mhu_v3_x_error_t err;
    struct mhu_v3_x_dev_t *dev;
    uint32_t ch;
    uint8_t num_ch;

    if (mhu_receiver_dev == NULL) {
        return MHU_ERR_INVALID_ARG;
    }

    dev = ((struct mhu_v3_x_wrapper_dev_t *)mhu_receiver_dev)->mhu_v3_x_dev;

    if (dev == NULL || dev->base == 0) {
        return MHU_ERR_INVALID_ARG;
    }

    /* Initialize MHUv3 */
    err = mhu_v3_x_driver_init(dev);
    if (err != MHU_V_3_X_ERR_NONE) {
        return error_mapping_to_mhu_error_t(err);
    }

    /* Read the number of doorbell channels implemented in the MHU */
    err = mhu_v3_x_get_num_channel_implemented(
        dev, MHU_V3_X_CHANNEL_TYPE_DBCH, &num_ch);
    if (err != MHU_V_3_X_ERR_NONE) {
        return error_mapping_to_mhu_error_t(err);
    } else if (num_ch == 0) {
        /* This wrapper requires at least 1 channel to be implemented */
        return MHU_ERR_UNSUPPORTED;
    }

    for (ch = 0; ch < num_ch; ++ch) {
        /* Clear the doorbell channel */
        err = mhu_v3_x_doorbell_clear(dev, ch, UINT32_MAX);
        if (err != MHU_V_3_X_ERR_NONE) {
            return error_mapping_to_mhu_error_t(err);
        }

        /* Unmask doorbell channel interrupt */
        err = mhu_v3_x_doorbell_mask_clear(dev, ch, UINT32_MAX);
        if (err != MHU_V_3_X_ERR_NONE) {
            return error_mapping_to_mhu_error_t(err);
        }

        /*
         * Enable the doorbell channel's contribution to mailbox combined
         * interrupt.
         */
        err = mhu_v3_x_channel_interrupt_enable(dev, ch,
                                                    MHU_V3_X_CHANNEL_TYPE_DBCH);
        if (err != MHU_V_3_X_ERR_NONE) {
            return error_mapping_to_mhu_error_t(err);
        }
    }

    return MHU_ERR_NONE;
}

enum mhu_error_t mhu_send_data(void *mhu_sender_dev, const uint8_t *send_buffer,
                               size_t size)
{
    enum mhu_error_t mhu_err;
    uint32_t msg_len;
    struct mhu_v3_x_dev_t *dev;
    struct mhu_v3_x_wrapper_dev_t *wrapper_dev;

    if (size == 0) {
        return MHU_ERR_NONE;
    }

    if (mhu_sender_dev == NULL) {
        return MHU_ERR_INVALID_ARG;
    }

    wrapper_dev = (struct mhu_v3_x_wrapper_dev_t *)mhu_sender_dev;
    dev = wrapper_dev->mhu_v3_x_dev;
    msg_len = (uint32_t)size;

    if (dev == NULL || dev->base == 0) {
        return MHU_ERR_INVALID_ARG;
    }

    mhu_err = validate_buffer_params(wrapper_dev, (uintptr_t)send_buffer, size);
    if (mhu_err != MHU_ERR_NONE) {
        return mhu_err;
    }

    /*
     * First 4 bytes represents the header which currently stores the size
     * of msg. Rest of buffer holds the actual message.
     */
    memcpy((void *)wrapper_dev->mhu_outband_buf_base, (void *)&msg_len,
                 MHU3_OUTBAND_BUF_HEADER_SIZE);

    /* Copy the message */
    memcpy((void *)(wrapper_dev->mhu_outband_buf_base +
                MHU3_OUTBAND_BUF_HEADER_SIZE),
           (void *)send_buffer, msg_len);
    /*
     * Use only the last channel and the flag to ring the doorbell on receiver.
     * After receiver is done with this transaction, it needs to clear the flags
     * bits on the same channel or else transmitter will continue waiting on the
     * status bit indefinitely.
     */
    mhu_err = signal_and_wait_for_clear(wrapper_dev, wrapper_dev->pbx_dbch_flag);
    if (mhu_err != MHU_ERR_NONE) {
        return mhu_err;
    }

    return MHU_ERR_NONE;
}

enum mhu_error_t mhu_receive_data(void *mhu_receiver_dev,
                                  uint8_t *receive_buffer, size_t *size)
{
    enum mhu_error_t mhu_err;
    uint32_t msg_len;
    struct mhu_v3_x_dev_t *dev;
    struct mhu_v3_x_wrapper_dev_t *wrapper_dev;

    if (mhu_receiver_dev == NULL) {
        return MHU_ERR_INVALID_ARG;
    }

    wrapper_dev = (struct mhu_v3_x_wrapper_dev_t *)mhu_receiver_dev;
    dev = wrapper_dev->mhu_v3_x_dev;

    mhu_err = validate_buffer_params(wrapper_dev ,(uintptr_t)receive_buffer, *size);
    if (mhu_err != MHU_ERR_NONE) {
        return mhu_err;
    }

    /*
     * Use only the last channel to receive reply from transmitter.
     */
    mhu_err = wait_for_signal_and_clear(wrapper_dev, wrapper_dev->pbx_dbch_flag);
    if (mhu_err != MHU_ERR_NONE) {
        return mhu_err;
    }

    /*
     * First 4 bytes represents the header which currently stores the size
     * of msg. Rest of buffer holds the actual message.
     */
    memcpy((void *)&msg_len, (void *)wrapper_dev->mhu_outband_buf_base,
           MHU3_OUTBAND_BUF_HEADER_SIZE);
    if (*size < msg_len) {
        return MHU_ERR_UNSUPPORTED;
    }

    *size = msg_len;

    /* Copy the message */
    memcpy((void *)receive_buffer,
           (void *)(wrapper_dev->mhu_outband_buf_base +
               MHU3_OUTBAND_BUF_HEADER_SIZE),
           msg_len);

    return MHU_ERR_NONE;
}
