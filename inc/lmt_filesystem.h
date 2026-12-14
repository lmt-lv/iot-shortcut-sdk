/*
 * Copyright 2025 Latvijas Mobilais Telefons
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

#ifndef LMT_FILESYSTEM_H
#define LMT_FILESYSTEM_H

#include <stdbool.h>
#include <stddef.h>
#include <zephyr/fs/fs.h>
#include <zephyr/kvss/nvs.h>
#include <zephyr/fs/littlefs.h>
#include <zephyr/storage/flash_map.h>


/**
 * @brief NVS instance for the dedicated 'nvs_storage' partition.
 *
 * Exposed so components can persist small records that survive reboots and
 * firmware upgrades. Record id 0xFFFE is reserved for the firmware upgrade
 * magic byte (0xFFFF is reserved by NVS internally); do not reuse it.
 */
extern struct nvs_fs fs_nvs;

/**
 * @brief Creates and initializes LittleFS file system.
 *
 * The external flash is powered only while this call needs it.
 *
 * @return 0 on success, negative errno code on fail.
 */
int fsInit(void);

/**
 * @brief Unmounts and deinitializes LittleFS file system.
 *
 * The external flash is powered only while this call needs it.
 *
 * @return 0 on success, negative errno code on fail.
 */
int fsDeinit(void);

/**
 * @brief Erase external flash memory.
 *
 * The external flash is powered only while this call needs it.
 *
 * @return 0 on success, negative errno code on fail.
 */
int flashErase(void);

/**
 * @brief Writes text to a log file.
 *
 * The external flash is powered only while this call needs it.
 *
 * @param filename The name of the file to write to.
 * @param text The text to write to the file.
 * @return The number of bytes written on success, negative value otherwise
 */
int fileWrite(const char *filename, char *text);

/**
 * @brief Creates or overwrites file
 *
 * The external flash is powered only while this call needs it.
 *
 * @param filename The name of the file to write to.
 * @param text The text to write to the file.
 * @return The number of bytes written on success, negative value otherwise
 */
int fileOverwrite(const char *filename, char *text);

/**
 * @brief Reads text from a log file.
 *
 * The external flash is powered only while this call needs it.
 *
 * @param filename The name of the file to read from.
 * @param read_buffer The buffer to store the read text.
 * @param buffer_size The size of the buffer.
 * @param offset The offset to start reading from.
 * @param file_size The size of the file.
 * @return The number of bytes written on success, negative value otherwise
 */
int fileRead(const char *filename, char *read_buffer, size_t buffer_size, size_t offset,
             size_t file_size);

/**
 * @brief Gets the size of a file.
 *
 * The external flash is powered only while this call needs it.
 *
 * @param filename The name of the file to read from.
 * @return The size of the file in bytes on success, negative value otherwise
 */
int getFileSize(const char *filename);

/**
 * @brief Sets the amount of free space on the volume.
 *
 * The external flash is powered only while this call needs it.
 *
 * @param free_space The pointer to store the free space in.
 * @return 0 on success, -1 on fail.
 */
int getVolumeFreeSpace(unsigned long *free_space);

/**
 * @brief Finds the oldest file with a given prefix by comparing timestamps.
 *
 * The external flash is powered only while this call needs it.
 *
 * @param fileprefix The prefix of the file to search for - "app_" usually
 * @param oldest_file argument where the oldest file name will be stored.
 * @param upload true when all files with the same prefix need to be uploaded
 * @return number of files found with given prefix.
 */
char getOldestFile(const char *fileprefix, char *oldest_file, bool upload);

/**
 * @brief Deletes file from the file system.
 *
 * The external flash is powered only while this call needs it.
 *
 * @param filename The name of the file to delete.
 * @return 0 on success, negative errno code on fail
 */
int deleteFile(const char *filename);

/**
 * @brief Function to rename file
 *
 * The external flash is powered only while this call needs it.
 *
 * @param old_name The old name of the file
 * @param new_name The new name of the file
 * @return 0 on success, negative errno code on fail
 */
int renameFile(const char *old_name, const char *new_name);

#endif // LMT_FILESYSTEM_H