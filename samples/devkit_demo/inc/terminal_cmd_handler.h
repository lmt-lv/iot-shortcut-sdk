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
 * @file terminal_cmd_handler.h
 * @brief Interface for running terminal commands from code
 *
 * This header provides a function to run a command received as a sequence of bytes (received from
 * server).
 */

#ifndef TERMINAL_CMD_HANDLER_H
#define TERMINAL_CMD_HANDLER_H

#include <stdint.h>

/**
 * @brief Run a command received as a sequence of bytes.
 *
 * This function takes a command (as an array of bytes) and its length, and executes it.
 *
 * @param cmd Pointer to the command data (array of bytes)
 * @param cmd_len Number of bytes in the command
 * @return 0 on success, negative error code on failure
 */
int runTerminalCmd(const uint8_t *cmd, uint8_t cmd_len);

#endif // TERMINAL_CMD_HANDLER_H
