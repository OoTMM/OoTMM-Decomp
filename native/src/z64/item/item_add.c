#include <z64.h>
#include <combo/item.h>

typedef int (*ItemAddFunc)(PlayState* play, s16 gi, u16 param);

int ItemAdd_OotNormal(PlayState* play, s16 gi, u16 param)
{
    return 0;
}

int ItemAdd_MmNormal(PlayState* play, s16 gi, u16 param)
{
    return 0;
}

static const ItemAddFunc kItemAddFuncs[] = {
    ItemAdd_OotNormal,
    ItemAdd_MmNormal,
};
