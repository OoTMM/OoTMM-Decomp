#ifndef COMBO_BUFFERS_H
#define COMBO_BUFFERS_H

#include <PR/ultratypes.h>

#if defined(__MM__)
# define COMBO_HEAP_SIZE 0x40000
#else
# define COMBO_HEAP_SIZE 0x100000
#endif

extern u8 gComboHeap[COMBO_HEAP_SIZE];

#endif
