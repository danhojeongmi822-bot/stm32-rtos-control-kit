/** @file driver_sync.h @brief Shared state synchronization for drivers and services. */
#ifndef DRIVER_SYNC_H
#define DRIVER_SYNC_H

#include <stddef.h>

/** @brief Copy a small, non-overlapping state block while preserving the caller's interrupt mask. */
void Driver_CopyState(void *destination, const void *source, size_t size);

#endif /* DRIVER_SYNC_H */
