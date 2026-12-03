#include "z64.h"
#include <combo.h>
#include <combo/item.h>
#include <string.h>

typedef struct
{
    u32 key;
    s16 gi;
    s16 giCloak;
}
ItemOverrideData;

static u32 sItemDataFileOffset;
static u32 sItemDataFileCount;

static void Item_InitOverrides(void)
{
    int id;

    if (sItemDataFileOffset)
        return;

    id = File_IndexFromID(FILEID_ITEM_OVERRIDES);
    sItemDataFileOffset = File_Offset(id);
    sItemDataFileCount = File_Size(id) / sizeof(ItemOverrideData);
}

u32 Item_QueryKey(const ItemQuery* q)
{
    u32 key;

    if (q->ovType == OV_NONE)
        return 0;

    key = (u32)(q->ovType & 0x7f) << 24;
    key |= (u32)q->sceneId << 16;
    key |= (u32)q->roomId << 8;
    key |= (u32)q->id;

#if defined(__MM__)
    key |= 0x80000000;
#endif

    return key;
}

void Item_Override(ItemOverride* o, const ItemQuery* q)
{
    __attribute__((aligned(8))) ItemOverrideData tmp;
    u32 key;
    u32 min;
    u32 max;
    u32 cursor;

    Item_InitOverrides();

    /* Set default result */
    memset(o, 0, sizeof(*o));
    o->gi = q->gi;
    o->giRaw = q->gi;

    /* Binary search */
    key = Item_QueryKey(q);
    min = 0;
    max = sItemDataFileCount;

    for (;;)
    {
        /* No match */
        if (min >= max)
            return;

        cursor = (min + max) / 2;
        DmaMgr_DmaRomToRam(sItemDataFileOffset + sizeof(tmp) * cursor, &tmp, sizeof(tmp));
        if (tmp.key < key)
            min = cursor + 1;
        else if (tmp.key > key)
            max = cursor;
        else
            break;
    }

    /* Match, copy data */
    o->gi = tmp.gi;
    o->giRaw = tmp.gi;
}
