#ifndef COMBO_HEAP_H
#define COMBO_HEAP_H

#include <PR/ultratypes.h>

void  ComboHeap_Init(void);
void* ComboHeap_Alloc(u32 size);
void  ComboHeap_Free(void* ptr);
void* ComboHeap_Realloc(void* ptr, u32 size);

#endif
