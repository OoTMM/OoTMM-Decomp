#ifndef COMBO_UTIL_H
#define COMBO_UTIL_H

#include <PR/ultratypes.h>

#define ARRAY_COUNT(arr)        (s32)(sizeof(arr) / sizeof(arr[0]))
#define ARRAY_COUNTU(arr)       (u32)(sizeof(arr) / sizeof(arr[0]))
#define ARRAY_COUNT_2D(arr)     (s32)(sizeof(arr) / sizeof(arr[0][0]))

#define static_assert(cond, msg) _Static_assert(cond, msg)

#endif
