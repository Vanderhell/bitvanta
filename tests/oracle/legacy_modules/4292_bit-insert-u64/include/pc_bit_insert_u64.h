#ifndef RM_BIT_INSERT_U64_H
#define RM_BIT_INSERT_U64_H
#include <stdbool.h>
#include <stdint.h>
/* Replace inclusive range [first_bit,last_bit] with right-aligned field.
 * Reject invalid bounds, null output, or an oversized field atomically. */
bool pc_bit_insert_u64(uint64_t value, uint8_t first_bit, uint8_t last_bit,
                       uint64_t field, uint64_t *result);
#endif
