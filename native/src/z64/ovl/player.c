#include "z64.h"
#include <combo/item.h>

void Player_UpdateCurrentGetItemDraw(Player* this, PlayState* play) {
    ItemOverride o;

    Item_Override(&o, &this->itemQ);
    this->drawGetItem = o.gi;
}
