#ifndef COMBO_SAVE_CUSTOM_H
#define COMBO_SAVE_CUSTOM_H

#include <PR/ultratypes.h>

enum {
    SAVE_FLAG_CLOCK_OOT,
    SAVE_FLAG_SHOVEL_OOT,
    SAVE_FLAG_SHOVEL_MM,
    SAVE_FLAG_MAX,
};

typedef struct
{
    u8 saveFlags[(SAVE_FLAG_MAX + 7) / 8];
}
CustomSave;

#endif
