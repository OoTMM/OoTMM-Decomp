#ifndef COMBO_ITEM_H
#define COMBO_ITEM_H

#include <PR/ultratypes.h>
#include <combo/gi.h>
#include <combo/item/item_id.h>
#include <combo/item/note_id.h>
#include <combo/item/quest_id.h>
#include <combo/item/xitem_id.h>

/* Item add helpers */
#define ITEMADD_OOT_RUPEE                0x00
#define ITEMADD_MM_RUPEE                 0x01
#define ITEMADD_OOT_WALLET               0x02
#define ITEMADD_MM_WALLET                0x03
#define ITEMADD_OOT_BOMBS                0x04
#define ITEMADD_MM_BOMBS                 0x05
#define ITEMADD_OOT_NUTS                 0x06
#define ITEMADD_MM_NUTS                  0x07
#define ITEMADD_OOT_NUT_UPGRADE          0x08
#define ITEMADD_OOT_BOMBCHU              0x09
#define ITEMADD_MM_BOMBCHU               0x0a
#define ITEMADD_OOT_ARROWS               0x0b
#define ITEMADD_MM_ARROWS                0x0c
#define ITEMADD_OOT_BOW                  0x0d
#define ITEMADD_MM_BOW                   0x0e
#define ITEMADD_OOT_SEEDS                0x0f
#define ITEMADD_OOT_SLINGSHOT            0x10
#define ITEMADD_OOT_NORMAL               0x11
#define ITEMADD_MM_NORMAL                0x12
#define ITEMADD_OOT_STICKS               0x13
#define ITEMADD_MM_STICKS                0x14
#define ITEMADD_OOT_STICK_UPGRADE        0x15
#define ITEMADD_OOT_HOOKSHOT             0x16
#define ITEMADD_MM_HOOKSHOT              0x17
#define ITEMADD_OOT_TRADE_CHILD          0x18
#define ITEMADD_OOT_TRADE_ADULT          0x19
#define ITEMADD_MM_TRADE1                0x1a
#define ITEMADD_MM_TRADE2                0x1b
#define ITEMADD_MM_TRADE3                0x1c
#define ITEMADD_OOT_OCARINA              0x1d
#define ITEMADD_MM_OCARINA               0x1e
#define ITEMADD_OOT_BOTTLE_NEW           0x1f
#define ITEMADD_OOT_BOTTLE_REFILL        0x20
#define ITEMADD_MM_BOTTLE_NEW            0x21
#define ITEMADD_MM_BOTTLE_REFILL         0x22
#define ITEMADD_OOT_BEANS                0x23
#define ITEMADD_MM_BEANS                 0x24
#define ITEMADD_OOT_SWORD                0x25
#define ITEMADD_MM_SWORD                 0x26
#define ITEMADD_OOT_BOMB_BAG             0x27
#define ITEMADD_MM_BOMB_BAG              0x28
#define ITEMADD_OOT_SHIELD               0x29
#define ITEMADD_MM_SHIELD                0x2a
#define ITEMADD_TUNIC                    0x2b
#define ITEMADD_BOOTS                    0x2c
#define ITEMADD_OOT_STRENGTH             0x2d
#define ITEMADD_OOT_SCALE                0x2e
#define ITEMADD_OOT_QUEST                0x2f
#define ITEMADD_MM_QUEST                 0x30
#define ITEMADD_OOT_HEART                0x31
#define ITEMADD_MM_HEART                 0x32
#define ITEMADD_OOT_DEFENSE_UPGRADE      0x33
#define ITEMADD_MM_DEFENSE_UPGRADE       0x34
#define ITEMADD_OOT_HEART_PIECE          0x35
#define ITEMADD_MM_HEART_PIECE           0x36
#define ITEMADD_OOT_SMALL_KEY            0x37
#define ITEMADD_MM_SMALL_KEY             0x38
#define ITEMADD_OOT_KEY_RING             0x39
#define ITEMADD_MM_KEY_RING              0x3a
#define ITEMADD_OOT_SKELETON_KEY         0x3b
#define ITEMADD_MM_SKELETON_KEY          0x3c
#define ITEMADD_OOT_BOSS_KEY             0x3d
#define ITEMADD_MM_BOSS_KEY              0x3e
#define ITEMADD_OOT_COMPASS              0x3f
#define ITEMADD_MM_COMPASS               0x40
#define ITEMADD_OOT_MAP                  0x41
#define ITEMADD_MM_MAP                   0x42
#define ITEMADD_SILVER_RUPEE             0x43
#define ITEMADD_SILVER_POUCH             0x44
#define ITEMADD_MAGICAL_RUPEE            0x45
#define ITEMADD_GS_TOKEN                 0x46
#define ITEMADD_GS_TOKEN_SWAMP           0x47
#define ITEMADD_GS_TOKEN_OCEAN           0x48
#define ITEMADD_OOT_MAGIC_UPGRADE        0x49
#define ITEMADD_MM_MAGIC_UPGRADE         0x4a
#define ITEMADD_STRAY_FAIRY              0x4b
#define ITEMADD_TRIFORCE                 0x4c
#define ITEMADD_COIN                     0x4d
#define ITEMADD_OOT_BUTTON               0x4e
#define ITEMADD_MM_BUTTON                0x4f
#define ITEMADD_MM_KEG                   0x50
#define ITEMADD_MM_SPIN_UPGRADE          0x51
#define ITEMADD_OOT_SOUL                 0x52
#define ITEMADD_MM_SOUL                  0x53
#define ITEMADD_POND_FISH                0x54
#define ITEMADD_WORLD_MAP                0x55
#define ITEMADD_OWL                      0x56
#define ITEMADD_OOT_MAGIC                0x57
#define ITEMADD_MM_MAGIC                 0x58
#define ITEMADD_OOT_BOMBCHU_BAG          0x59
#define ITEMADD_MM_BOMBCHU_BAG           0x5a
#define ITEMADD_OOT_FAIRY_BIG            0x5b
#define ITEMADD_MM_FAIRY_BIG             0x5c
#define ITEMADD_MM_SCALE                 0x5d
#define ITEMADD_MM_STRENGTH              0x5e
#define ITEMADD_MM_CLOCK                 0x5f
#define ITEMADD_ENDGAME                  0x60
#define ITEMADD_OOT_SONG_EMPTINESS       0x61
#define ITEMADD_OOT_SWORD_EXTRA          0x62
#define ITEMADD_MM_GFS_HAMMER            0x63
#define ITEMADD_MM_PICTO_BOOM            0x64
#define ITEMADD_MM_STICK_UPGRADE         0x65
#define ITEMADD_MM_NUT_UPGRADE           0x66
#define ITEMADD_MM_STONE_AGONY           0x67
#define ITEMADD_OOT_SPIN_UPGRADE         0x68
#define ITEMADD_TRAP                     0x69
#define ITEMADD_SONG_NOTE                0x6a
#define ITEMADD_TRANSCENDENT_FAIRY       0x6b
#define ITEMADD_OOT_SONG_HEALING         0x6c
#define ITEMADD_OOT_SONG_SOARING         0x6d
#define ITEMADD_OOT_SONG_AWAKENING       0x6e
#define ITEMADD_OOT_SONG_GORON_HALF      0x6f
#define ITEMADD_OOT_SONG_GORON           0x70
#define ITEMADD_OOT_SONG_ZORA            0x71
#define ITEMADD_OOT_SONG_ORDER           0x72
#define ITEMADD_MM_SONG_OOT              0x73
#define ITEMADD_OOT_PLATINUM_TOKEN       0x74
#define ITEMADD_MM_PLATINUM_TOKEN        0x75
#define ITEMADD_OOT_KEG                  0x76
#define ITEMADD_OOT_HAMMER_GFS           0x77
#define ITEMADD_OOT_RUSTY_KEY            0x78
#define ITEMADD_MM_RUSTY_KEY             0x79
#define ITEMADD_MM_SLINGSHOT             0x7a
#define ITEMADD_MM_SEEDS                 0x7b
#define ITEMADD_MM_STONEGERUDOSKULL      0x7c
#define ITEMADD_MM_GIBDOSPOOKY           0x7d
#define ITEMADD_MM_FIERCE_DEITY_ADULT    0x7e
#define ITEMADD_SAVE_FLAG                0x7f
#define ITEMADD_NONE                     0xff

/* Item slots */
#define SLOT_OOT_DEKU_STICK             0x00
#define SLOT_OOT_DEKU_NUT               0x01
#define SLOT_OOT_BOMB                   0x02
#define SLOT_OOT_BOW                    0x03
#define SLOT_OOT_ARROW_FIRE             0x04
#define SLOT_OOT_DINS_FIRE              0x05
#define SLOT_OOT_SLINGSHOT              0x06
#define SLOT_OOT_OCARINA                0x07
#define SLOT_OOT_BOMBCHU                0x08
#define SLOT_OOT_HOOKSHOT               0x09
#define SLOT_OOT_ARROW_ICE              0x0A
#define SLOT_OOT_FARORES_WIND           0x0B
#define SLOT_OOT_BOOMERANG              0x0C
#define SLOT_OOT_LENS_OF_TRUTH          0x0D
#define SLOT_OOT_MAGIC_BEAN             0x0E
#define SLOT_OOT_HAMMER                 0x0F
#define SLOT_OOT_ARROW_LIGHT            0x10
#define SLOT_OOT_NAYRUS_LOVE            0x11
#define SLOT_OOT_BOTTLE_1               0x12
#define SLOT_OOT_BOTTLE_2               0x13
#define SLOT_OOT_BOTTLE_3               0x14
#define SLOT_OOT_BOTTLE_4               0x15
#define SLOT_OOT_TRADE_ADULT            0x16
#define SLOT_OOT_TRADE_CHILD            0x17

#define SLOT_MM_OCARINA                 0x00
#define SLOT_MM_BOW                     0x01
#define SLOT_MM_ARROW_FIRE              0x02
#define SLOT_MM_ARROW_ICE               0x03
#define SLOT_MM_ARROW_LIGHT             0x04
#define SLOT_MM_TRADE_DEED              0x05
#define SLOT_MM_BOMB                    0x06
#define SLOT_MM_BOMBCHU                 0x07
#define SLOT_MM_DEKU_STICK              0x08
#define SLOT_MM_DEKU_NUT                0x09
#define SLOT_MM_MAGIC_BEANS             0x0A
#define SLOT_MM_TRADE_KEY_MAMA          0x0B
#define SLOT_MM_POWDER_KEG              0x0C
#define SLOT_MM_PICTOGRAPH_BOX          0x0D
#define SLOT_MM_LENS_OF_TRUTH           0x0E
#define SLOT_MM_HOOKSHOT                0x0F
#define SLOT_MM_SWORD_GREAT_FAIRY       0x10
#define SLOT_MM_TRADE_COUPLE            0x11
#define SLOT_MM_BOTTLE_1                0x12
#define SLOT_MM_BOTTLE_2                0x13
#define SLOT_MM_BOTTLE_3                0x14
#define SLOT_MM_BOTTLE_4                0x15
#define SLOT_MM_BOTTLE_5                0x16
#define SLOT_MM_BOTTLE_6                0x17
#define SLOT_MM_MASK_POSTMAN            0x18
#define SLOT_MM_MASK_ALL_NIGHT          0x19
#define SLOT_MM_MASK_BLAST              0x1A
#define SLOT_MM_MASK_STONE              0x1B
#define SLOT_MM_MASK_GREAT_FAIRY        0x1C
#define SLOT_MM_MASK_DEKU               0x1D
#define SLOT_MM_MASK_KEATON             0x1E
#define SLOT_MM_MASK_BREMEN             0x1F
#define SLOT_MM_MASK_BUNNY              0x20
#define SLOT_MM_MASK_DON_GERO           0x21
#define SLOT_MM_MASK_SCENTS             0x22
#define SLOT_MM_MASK_GORON              0x23
#define SLOT_MM_MASK_ROMANI             0x24
#define SLOT_MM_MASK_CIRCUS_LEADER      0x25
#define SLOT_MM_MASK_KAFEI              0x26
#define SLOT_MM_MASK_COUPLE             0x27
#define SLOT_MM_MASK_TRUTH              0x28
#define SLOT_MM_MASK_ZORA               0x29
#define SLOT_MM_MASK_KAMARO             0x2A
#define SLOT_MM_MASK_GIBDO              0x2B
#define SLOT_MM_MASK_GARO               0x2C
#define SLOT_MM_MASK_CAPTAIN            0x2D
#define SLOT_MM_MASK_GIANT              0x2E
#define SLOT_MM_MASK_FIERCE_DEITY       0x2F

#define SLOT_NONE 0xff

#define OV_NONE         0x00
#define OV_CHEST        0x01
#define OV_COLLECTIBLE  0x02
#define OV_NPC          0x03
#define OV_GS           0x04
#define OV_SF           0x05
#define OV_COW          0x06
#define OV_SHOP         0x07
#define OV_SCRUB        0x08
#define OV_SR           0x09
#define OV_FISH         0x0a
#define OV_XFLAG        0x10

#define OVF_RENEW             (1 << 0)
#define OVF_PRECOND           (1 << 1)

#define ITEM_QUERY_INIT {0}

typedef struct ItemQuery
{
    s16 gi;
    s16 giRenew;
    u16 ovFlags;
    u8  ovType;
    u8  sceneId;
    u8  roomId;
    u8  id;
    u8  from;
}
ItemQuery;

typedef struct ItemOverride
{
    u8  player;
    u8  playerFrom;
    u8  playerName[8];
    s16 giRaw;
    s16 gi;
    s16 cloakGi;
}
ItemOverride;

typedef struct PlayState PlayState;

void Item_Override(ItemOverride* o, const ItemQuery* q);
int Item_Add(PlayState* play, s16 gi);

#endif
