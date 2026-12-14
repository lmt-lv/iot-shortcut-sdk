/*
 * Copyright 2026 Latvijas Mobilais Telefons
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

/**
 * @file terminal_cmd_handler.c
 *
 * @brief This file implements a simple command handler for terminal/serial commands.
 *
 * Currently, the handler is designed to process single-character commands (e.g., 'E' for erase, 'R'
 * for reboot). The implementation can be easily extended to support multi-character or more complex
 * commands in the future.
 */
#include "terminal_cmd_handler.h"
#include "lmt_coap_manager.h"
#include "lmt_storage_manager.h"
#include <errno.h>
#include <string.h>
#include <zephyr/sys/reboot.h>

#define PRE_REBOOT_DELAY K_SECONDS(10)
// List of supported commands
#define CMD_ERASE_FLASH 'E'
#define CMD_REBOOT      'R'

/**
 * @brief Reboot work handler, otherwise modem shutdown causes assert trigger if called from ISR
 *
 * @param work Pointer to the work item
 */
static void rebootWorkHandler(struct k_work *work)
{
    modemShutdown();
    sys_reboot(SYS_REBOOT_COLD);
}

K_WORK_DEFINE(reboot_work, rebootWorkHandler);

/**
 * @brief Reboot timer handler
 *
 * @param timer_id Pointer to the timer
 */
static void rebootTimerHandler(struct k_timer *timer_id)
{
    k_work_submit(&reboot_work);
}

K_TIMER_DEFINE(reboot_timer, rebootTimerHandler, NULL);

int runTerminalCmd(const uint8_t *cmd, uint8_t cmd_len)
{
    int err = 0;

    if(cmd == NULL || cmd_len == 0)
    {
        return -EINVAL;
    }

    switch(*cmd)
    {
        case CMD_ERASE_FLASH:
            err = eraseFlash();
            if(err)
            {
                return err;
            }
            break;

        case CMD_REBOOT:
            // Reboot after PRE_REBOOT_DELAY, so that the command response is sent first
            k_timer_start(&reboot_timer, PRE_REBOOT_DELAY, K_NO_WAIT);
            break;

        default:
            return -ENOTSUP;
    }

    return 0;
}
