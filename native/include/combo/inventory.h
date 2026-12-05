#ifndef COMBO_INVENTORY_H
#define COMBO_INVENTORY_H

#include <PR/ultratypes.h>

#if defined(__OOT__)
# define gItemSlots gItemSlotsOot
#endif

#if defined(__MM__)
# define gItemSlots gItemSlotsMm
#endif

extern u8 gItemSlotsOot[];
extern u8 gItemSlotsMm[];

#endif
