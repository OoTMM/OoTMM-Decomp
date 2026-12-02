#ifndef COMBO_CACHE_H
#define COMBO_CACHE_H

#include <PR/ultratypes.h>

void ComboCache_Init(void);
void ComboCache_Reset(void);
void ComboCache_Update(void);
void* ComboCache_GetObject(u16 objectId);

#endif
