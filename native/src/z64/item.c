#include <combo/item.h>
#include <string.h>

void Item_Override(ItemOverride* o, const ItemQuery* q)
{
    /* Dummy */
    memset(o, 0, sizeof(*o));
    o->gi = q->gi;
    o->giRaw = q->gi;
}
