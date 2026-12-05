#include "z64.h"
#include <combo/item.h>
#include <combo/text.h>

void Player_UpdateCurrentGetItemDraw(Player* this, PlayState* play) {
    ItemOverride o;

    Item_Override(&o, &this->itemQ);
    this->drawGetItem = o.gi;
}

void Player_GetItemText(PlayState* play, Player* this)
{
    ItemOverride o;
    char* text;

    Item_Override(&o, &this->itemQ);

    Message_StartTextbox(play, 0x1000, &this->actor);
    text = TEXT_BUFFER(play);
    Text_AppendStr(&text, "You got ");
    Text_AppendItemName(&text, o.gi, TF_NONE);
    Text_AppendStr(&text, "!" TEXT_STR_END);
}

s32 Player_GetItem(PlayState* play, Player* this) {
    if (this->getItemId == GI_NONE) {
        return 1;
    }

    if (this->av1.actionVar1 == 0) {
        this->av1.actionVar1 = 1;
        Player_GetItemText(play, this);
        Audio_PlaySfx(NA_SE_SY_GET_BOXITEM);
    } else {
        if (Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) {
            this->getItemId = GI_NONE;
        }
    }

    return 0;
}
