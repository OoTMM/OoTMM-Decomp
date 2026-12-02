#include <combo/cache.h>
#include <combo/heap.h>
#include "z64.h"

#define CACHE_TTL 4

typedef struct ComboCacheEntry
{
    u16 objectId;
    u8 ttl;
    struct ComboCacheEntry* next;
    __attribute__((aligned(8))) u8 data[];
}
ComboCacheEntry;

static ComboCacheEntry* sCacheList;

void ComboCache_Init(void)
{
    ComboCache_Reset();
}

void ComboCache_Reset(void)
{
    ComboCacheEntry* l;
    ComboCacheEntry* next;

    l = sCacheList;
    while (l)
    {
        next = l->next;
        ComboHeap_Free(l);
        l = next;
    }
    sCacheList = NULL;
}

void ComboCache_Update(void)
{
    ComboCacheEntry** prev;
    ComboCacheEntry* entry;

    prev = &sCacheList;
    while (*prev)
    {
        entry = *prev;
        entry->ttl--;
        if (entry->ttl == 0)
        {
            *prev = entry->next;
            ComboHeap_Free(entry);
        }
        else
        {
            prev = &entry->next;
        }
    }
}

void* ComboCache_GetObject(u16 objectId)
{
    ComboCacheEntry* entry;
    u32 vrom;
    u32 size;

    /* Already loaded */
    for (entry = sCacheList; entry; entry = entry->next)
    {
        if (entry->objectId == objectId)
        {
            entry->ttl = CACHE_TTL;
            return entry->data;
        }
    }

    /* Skip invalid and empty objects */
    if (objectId >= OBJECT_ID_MAX)
        return NULL;
    vrom = gObjectTable[objectId].vromStart;
    size = gObjectTable[objectId].vromEnd - vrom;
    if (size == 0)
        return NULL;

    /* Load the object */
    entry = ComboHeap_Alloc(sizeof(ComboCacheEntry) + size);
    if (!entry)
        return NULL;
    if (DmaMgr_RequestSync(entry->data, vrom, size) != 0)
    {
        ComboHeap_Free(entry);
        return NULL;
    }

    /* Add it to the list */
    entry->objectId = objectId;
    entry->ttl = CACHE_TTL;
    entry->next = sCacheList;
    sCacheList = entry;
    return entry->data;
}
