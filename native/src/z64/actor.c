#include "z64.h"
#include <combo/actor.h>
#include <string.h>

int Actor_OfferGetItemQueryImpl(Actor* actor, struct PlayState* play, const ItemQuery* q, f32 xzRange, f32 yRange, int isChest)
{
    s16 gi;
    Player* player;

    gi = q->gi;
    if (gi == GI_NONE)
        gi = GI_NOTHING;

    if (isChest)
        gi = -gi;

    if (Actor_OfferGetItem(actor, play, gi, xzRange, yRange)) {
        player = GET_PLAYER(play);
        memcpy(&player->itemQ, q, sizeof(*q));
        return 1;
    }

    return 0;
}

int Actor_OfferGetItemQuery(Actor* actor, struct PlayState* play, const ItemQuery* q, f32 xzRange, f32 yRange)
{
    return Actor_OfferGetItemQueryImpl(actor, play, q, xzRange, yRange, 0);
}

int Actor_OfferGetItemQueryChest(Actor* actor, struct PlayState* play, const ItemQuery* q, f32 xzRange, f32 yRange)
{
    return Actor_OfferGetItemQueryImpl(actor, play, q, xzRange, yRange, 1);
}
