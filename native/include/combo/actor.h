#ifndef COMBO_ACTOR_H
#define COMBO_ACTOR_H

#include <combo/item.h>

typedef struct Actor Actor;
typedef struct PlayState PlayState;

int Actor_OfferGetItemQueryImpl(Actor* actor, struct PlayState* play, const ItemQuery* q, f32 xzRange, f32 yRange, int isChest);
int Actor_OfferGetItemQuery(Actor* actor, struct PlayState* play, const ItemQuery* q, f32 xzRange, f32 yRange);
int Actor_OfferGetItemQueryChest(Actor* actor, struct PlayState* play, const ItemQuery* q, f32 xzRange, f32 yRange);

#endif
