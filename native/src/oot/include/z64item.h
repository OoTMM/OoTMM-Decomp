#ifndef Z64ITEM_H
#define Z64ITEM_H

#include <combo/item.h>

// Note that z_kaleido_scope.c assumes that the dimensions and texture format here also matches the dimensions and
// texture format for MAP_NAME_TEX1_*
#define ITEM_NAME_TEX_WIDTH 128
#define ITEM_NAME_TEX_HEIGHT 16
#define ITEM_NAME_TEX_SIZE ((ITEM_NAME_TEX_WIDTH * ITEM_NAME_TEX_HEIGHT) / 2) // 128x16 IA4 texture

typedef enum EquipmentType {
    /* 0 */ EQUIP_TYPE_SWORD,
    /* 1 */ EQUIP_TYPE_SHIELD,
    /* 2 */ EQUIP_TYPE_TUNIC,
    /* 3 */ EQUIP_TYPE_BOOTS,
    /* 4 */ EQUIP_TYPE_MAX
} EquipmentType;

// `EquipInv*` enums are for Inventory.equipment (for example used in the `CHECK_OWNED_EQUIP` macro)

typedef enum EquipInvSword {
    /* 0 */ EQUIP_INV_SWORD_KOKIRI,
    /* 1 */ EQUIP_INV_SWORD_MASTER,
    /* 2 */ EQUIP_INV_SWORD_BIGGORON,
    /* 3 */ EQUIP_INV_SWORD_BROKENGIANTKNIFE
} EquipInvSword;

typedef enum EquipInvShield {
    /* 0 */ EQUIP_INV_SHIELD_DEKU,
    /* 1 */ EQUIP_INV_SHIELD_HYLIAN,
    /* 2 */ EQUIP_INV_SHIELD_MIRROR
} EquipInvShield;

typedef enum EquipInvTunic {
    /* 0 */ EQUIP_INV_TUNIC_KOKIRI,
    /* 1 */ EQUIP_INV_TUNIC_GORON,
    /* 2 */ EQUIP_INV_TUNIC_ZORA
} EquipInvTunic;

typedef enum EquipInvBoots {
    /* 0 */ EQUIP_INV_BOOTS_KOKIRI,
    /* 1 */ EQUIP_INV_BOOTS_IRON,
    /* 2 */ EQUIP_INV_BOOTS_HOVER
} EquipInvBoots;

// `EquipValue*` enums are for ItemEquips.equipment (for example used in the `CUR_EQUIP_VALUE` macro)

typedef enum EquipValueSword {
    /* 0 */ EQUIP_VALUE_SWORD_NONE,
    /* 1 */ EQUIP_VALUE_SWORD_KOKIRI,
    /* 2 */ EQUIP_VALUE_SWORD_MASTER,
    /* 3 */ EQUIP_VALUE_SWORD_BIGGORON,
    /* 4 */ EQUIP_VALUE_SWORD_MAX
} EquipValueSword;

typedef enum EquipValueShield {
    /* 0 */ EQUIP_VALUE_SHIELD_NONE,
    /* 1 */ EQUIP_VALUE_SHIELD_DEKU,
    /* 2 */ EQUIP_VALUE_SHIELD_HYLIAN,
    /* 3 */ EQUIP_VALUE_SHIELD_MIRROR,
    /* 4 */ EQUIP_VALUE_SHIELD_MAX
} EquipValueShield;

typedef enum EquipValueTunic {
    /* 0 */ EQUIP_VALUE_TUNIC_NONE,
    /* 1 */ EQUIP_VALUE_TUNIC_KOKIRI,
    /* 2 */ EQUIP_VALUE_TUNIC_GORON,
    /* 3 */ EQUIP_VALUE_TUNIC_ZORA,
    /* 4 */ EQUIP_VALUE_TUNIC_MAX
} EquipValueTunic;

typedef enum EquipValueBoots {
    /* 0 */ EQUIP_VALUE_BOOTS_NONE,
    /* 1 */ EQUIP_VALUE_BOOTS_KOKIRI,
    /* 2 */ EQUIP_VALUE_BOOTS_IRON,
    /* 3 */ EQUIP_VALUE_BOOTS_HOVER,
    /* 4 */ EQUIP_VALUE_BOOTS_MAX
} EquipValueBoots;

typedef enum UpgradeType {
    /* 0x00 */ UPG_QUIVER,
    /* 0x01 */ UPG_BOMB_BAG,
    /* 0x02 */ UPG_STRENGTH,
    /* 0x03 */ UPG_SCALE,
    /* 0x04 */ UPG_WALLET,
    /* 0x05 */ UPG_BULLET_BAG,
    /* 0x06 */ UPG_DEKU_STICKS,
    /* 0x07 */ UPG_DEKU_NUTS,
    /* 0x08 */ UPG_MAX
} UpgradeType;

typedef enum QuestItem {
    /* 0x00 */ QUEST_MEDALLION_FOREST,
    /* 0x01 */ QUEST_MEDALLION_FIRE,
    /* 0x02 */ QUEST_MEDALLION_WATER,
    /* 0x03 */ QUEST_MEDALLION_SPIRIT,
    /* 0x04 */ QUEST_MEDALLION_SHADOW,
    /* 0x05 */ QUEST_MEDALLION_LIGHT,
    /* 0x06 */ QUEST_SONG_MINUET,
    /* 0x07 */ QUEST_SONG_BOLERO,
    /* 0x08 */ QUEST_SONG_SERENADE,
    /* 0x09 */ QUEST_SONG_REQUIEM,
    /* 0x0A */ QUEST_SONG_NOCTURNE,
    /* 0x0B */ QUEST_SONG_PRELUDE,
    /* 0x0C */ QUEST_SONG_LULLABY,
    /* 0x0D */ QUEST_SONG_EPONA,
    /* 0x0E */ QUEST_SONG_SARIA,
    /* 0x0F */ QUEST_SONG_SUN,
    /* 0x10 */ QUEST_SONG_TIME,
    /* 0x11 */ QUEST_SONG_STORMS,
    /* 0x12 */ QUEST_KOKIRI_EMERALD,
    /* 0x13 */ QUEST_GORON_RUBY,
    /* 0x14 */ QUEST_ZORA_SAPPHIRE,
    /* 0x15 */ QUEST_STONE_OF_AGONY,
    /* 0x16 */ QUEST_GERUDOS_CARD,
    /* 0x17 */ QUEST_SKULL_TOKEN,
    /* 0x18 */ QUEST_HEART_PIECE, // for `pauseCtx->cursorPoint[PAUSE_QUEST]`
    /* 0x1C */ QUEST_HEART_PIECE_COUNT = 0x1C // for accessing the `Inventory.questItems` bitfield
} QuestItem;

typedef enum DungeonItem {
    /* 0x00 */ DUNGEON_BOSS_KEY,
    /* 0x01 */ DUNGEON_COMPASS,
    /* 0x02 */ DUNGEON_MAP
} DungeonItem;

typedef int ItemID;

#define ITEM_SWORD_CS   0xFC
#define ITEM_NONE_FE    0xFE
#define ITEM_NONE       0xFF

#define ITEM_TRADE_CHILD ITEM_WEIRD_EGG
#define ITEM_TRADE_ADULT ITEM_POCKET_EGG

// Get Item result may vary depending on context (chest/shop/scrub/drop)
typedef int GetItemID;
typedef enum GetItemDrawID {
    /* 0x00 */ GID_BOTTLE_EMPTY,
    /* 0x01 */ GID_SMALL_KEY,
    /* 0x02 */ GID_SONG_MINUET,
    /* 0x03 */ GID_SONG_BOLERO,
    /* 0x04 */ GID_SONG_SERENADE,
    /* 0x05 */ GID_SONG_REQUIEM,
    /* 0x06 */ GID_SONG_NOCTURNE,
    /* 0x07 */ GID_SONG_PRELUDE,
    /* 0x08 */ GID_RECOVERY_HEART,
    /* 0x09 */ GID_BOSS_KEY,
    /* 0x0A */ GID_COMPASS,
    /* 0x0B */ GID_MEDALLION_FOREST,
    /* 0x0C */ GID_MEDALLION_FIRE,
    /* 0x0D */ GID_MEDALLION_WATER,
    /* 0x0E */ GID_MEDALLION_SPIRIT,
    /* 0x0F */ GID_MEDALLION_SHADOW,
    /* 0x10 */ GID_MEDALLION_LIGHT,
    /* 0x11 */ GID_DEKU_NUTS,
    /* 0x12 */ GID_HEART_CONTAINER,
    /* 0x13 */ GID_HEART_PIECE,
    /* 0x14 */ GID_QUIVER_30,
    /* 0x15 */ GID_QUIVER_40,
    /* 0x16 */ GID_QUIVER_50,
    /* 0x17 */ GID_BOMB_BAG_20,
    /* 0x18 */ GID_BOMB_BAG_30,
    /* 0x19 */ GID_BOMB_BAG_40,
    /* 0x1A */ GID_DEKU_STICK,
    /* 0x1B */ GID_DUNGEON_MAP,
    /* 0x1C */ GID_SHIELD_DEKU,
    /* 0x1D */ GID_MAGIC_JAR_SMALL,
    /* 0x1E */ GID_MAGIC_JAR_LARGE,
    /* 0x1F */ GID_BOMB,
    /* 0x20 */ GID_STONE_OF_AGONY,
    /* 0x21 */ GID_WALLET_ADULT,
    /* 0x22 */ GID_WALLET_GIANT,
    /* 0x23 */ GID_GERUDOS_CARD,
    /* 0x24 */ GID_ARROWS_5,
    /* 0x25 */ GID_ARROWS_10,
    /* 0x26 */ GID_ARROWS_30,
    /* 0x27 */ GID_BOMBCHU,
    /* 0x28 */ GID_EGG,
    /* 0x29 */ GID_SCALE_SILVER,
    /* 0x2A */ GID_SCALE_GOLDEN,
    /* 0x2B */ GID_SHIELD_HYLIAN,
    /* 0x2C */ GID_HOOKSHOT,
    /* 0x2D */ GID_LONGSHOT,
    /* 0x2E */ GID_OCARINA_OF_TIME,
    /* 0x2F */ GID_BOTTLE_MILK_FULL,
    /* 0x30 */ GID_MASK_KEATON,
    /* 0x31 */ GID_MASK_SPOOKY,
    /* 0x32 */ GID_SLINGSHOT,
    /* 0x33 */ GID_BOOMERANG,
    /* 0x34 */ GID_BOW,
    /* 0x35 */ GID_LENS_OF_TRUTH,
    /* 0x36 */ GID_BOTTLE_POTION_GREEN,
    /* 0x37 */ GID_BOTTLE_POTION_RED,
    /* 0x38 */ GID_BOTTLE_POTION_BLUE,
    /* 0x39 */ GID_SHIELD_MIRROR,
    /* 0x3A */ GID_ZELDAS_LETTER,
    /* 0x3B */ GID_TUNIC_GORON,
    /* 0x3C */ GID_TUNIC_ZORA,
    /* 0x3D */ GID_MAGIC_BEAN,
    /* 0x3E */ GID_FISH,
    /* 0x3F */ GID_POACHERS_SAW,
    /* 0x40 */ GID_HAMMER,
    /* 0x41 */ GID_GRASS,
    /* 0x42 */ GID_SWORD_BIGGORON,
    /* 0x43 */ GID_CUCCO,
    /* 0x44 */ GID_BOTTLE_RUTOS_LETTER,
    /* 0x45 */ GID_OCARINA_FAIRY,
    /* 0x46 */ GID_BOOTS_IRON,
    /* 0x47 */ GID_DEKU_SEEDS,
    /* 0x48 */ GID_SILVER_GAUNTLETS,
    /* 0x49 */ GID_GOLD_GAUNTLETS,
    /* 0x4A */ GID_NCOIN_YELLOW,
    /* 0x4B */ GID_NCOIN_RED,
    /* 0x4C */ GID_NCOIN_GREEN,
    /* 0x4D */ GID_NCOIN_BLUE,
    /* 0x4E */ GID_MASK_SKULL,
    /* 0x4F */ GID_MASK_BUNNY_HOOD,
    /* 0x50 */ GID_MASK_TRUTH,
    /* 0x51 */ GID_EYE_DROPS,
    /* 0x52 */ GID_ODD_POTION,
    /* 0x53 */ GID_ODD_MUSHROOM,
    /* 0x54 */ GID_CLAIM_CHECK,
    /* 0x55 */ GID_BROKEN_GORONS_SWORD,
    /* 0x56 */ GID_PRESCRIPTION,
    /* 0x57 */ GID_GORONS_BRACELET,
    /* 0x58 */ GID_SOLDOUT,
    /* 0x59 */ GID_EYEBALL_FROG,
    /* 0x5A */ GID_MASK_GORON,
    /* 0x5B */ GID_MASK_ZORA,
    /* 0x5C */ GID_MASK_GERUDO,
    /* 0x5D */ GID_COJIRO,
    /* 0x5E */ GID_BOOTS_HOVER,
    /* 0x5F */ GID_ARROW_FIRE,
    /* 0x60 */ GID_ARROW_ICE,
    /* 0x61 */ GID_ARROW_LIGHT,
    /* 0x62 */ GID_SKULL_TOKEN,
    /* 0x63 */ GID_DINS_FIRE,
    /* 0x64 */ GID_FARORES_WIND,
    /* 0x65 */ GID_NAYRUS_LOVE,
    /* 0x66 */ GID_BLUE_FIRE,
    /* 0x67 */ GID_BUG,
    /* 0x68 */ GID_BUTTERFLY,
    /* 0x69 */ GID_POE,
    /* 0x6A */ GID_FAIRY,
    /* 0x6B */ GID_BULLET_BAG,
    /* 0x6C */ GID_RUPEE_GREEN,
    /* 0x6D */ GID_RUPEE_BLUE,
    /* 0x6E */ GID_RUPEE_RED,
    /* 0x6F */ GID_BIG_POE,
    /* 0x70 */ GID_RUPEE_PURPLE,
    /* 0x71 */ GID_RUPEE_GOLD,
    /* 0x72 */ GID_BULLET_BAG_50,
    /* 0x73 */ GID_SWORD_KOKIRI,
    /* 0x74 */ GID_SKULL_TOKEN_2,
    /* 0x75 */ GID_MAX
} GetItemDrawID;

typedef enum ExchangeItemID {
    /* 0x00 */ EXCH_ITEM_NONE,
    /* 0x01 */ EXCH_ITEM_ZELDAS_LETTER,
    /* 0x02 */ EXCH_ITEM_WEIRD_EGG,
    /* 0x03 */ EXCH_ITEM_CHICKEN,
    /* 0x04 */ EXCH_ITEM_MAGIC_BEAN,
    /* 0x05 */ EXCH_ITEM_POCKET_EGG,
    /* 0x06 */ EXCH_ITEM_POCKET_CUCCO,
    /* 0x07 */ EXCH_ITEM_COJIRO,
    /* 0x08 */ EXCH_ITEM_ODD_MUSHROOM,
    /* 0x09 */ EXCH_ITEM_ODD_POTION,
    /* 0x0A */ EXCH_ITEM_POACHERS_SAW,
    /* 0x0B */ EXCH_ITEM_BROKEN_GORONS_SWORD,
    /* 0x0C */ EXCH_ITEM_PRESCRIPTION,
    /* 0x0D */ EXCH_ITEM_EYEBALL_FROG,
    /* 0x0E */ EXCH_ITEM_EYE_DROPS,
    /* 0x0F */ EXCH_ITEM_CLAIM_CHECK,
    /* 0x10 */ EXCH_ITEM_MASK_SKULL,
    /* 0x11 */ EXCH_ITEM_MASK_SPOOKY,
    /* 0x12 */ EXCH_ITEM_MASK_KEATON,
    /* 0x13 */ EXCH_ITEM_MASK_BUNNY_HOOD,
    /* 0x14 */ EXCH_ITEM_MASK_TRUTH,
    /* 0x15 */ EXCH_ITEM_MASK_GORON,
    /* 0x16 */ EXCH_ITEM_MASK_ZORA,
    /* 0x17 */ EXCH_ITEM_MASK_GERUDO,
    /* 0x18 */ EXCH_ITEM_BOTTLE_FISH,
    /* 0x19 */ EXCH_ITEM_BOTTLE_BLUE_FIRE,
    /* 0x1A */ EXCH_ITEM_BOTTLE_BUG,
    /* 0x1B */ EXCH_ITEM_BOTTLE_POE,
    /* 0x1C */ EXCH_ITEM_BOTTLE_BIG_POE,
    /* 0x1D */ EXCH_ITEM_BOTTLE_RUTOS_LETTER,
    /* 0x1E */ EXCH_ITEM_MAX
} ExchangeItemID;

#endif
