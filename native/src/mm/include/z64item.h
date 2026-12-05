#ifndef Z64ITEM_H
#define Z64ITEM_H

#include <combo/item.h>

#define DROP_TABLE_SIZE 16
#define DROP_TABLE_NUMBER 17

// TODO fill out these enums

typedef enum {
    /* 0 */ EQUIP_TYPE_SWORD,
    /* 1 */ EQUIP_TYPE_SHIELD,
    /* 2 */ EQUIP_TYPE_TUNIC, // Remnant of OoT
    /* 3 */ EQUIP_TYPE_MAX
} EquipmentType;

typedef enum {
    /* 0 */ EQUIP_VALUE_SWORD_NONE,
    /* 1 */ EQUIP_VALUE_SWORD_KOKIRI,
    /* 2 */ EQUIP_VALUE_SWORD_RAZOR,
    /* 3 */ EQUIP_VALUE_SWORD_GILDED,
    /* 4 */ EQUIP_VALUE_SWORD_DIETY,
    /* 5 */ EQUIP_VALUE_SWORD_MAX
} EquipValueSword;

typedef enum {
    /* 0 */ EQUIP_VALUE_SHIELD_NONE,
    /* 1 */ EQUIP_VALUE_SHIELD_HERO,
    /* 2 */ EQUIP_VALUE_SHIELD_MIRROR,
    /* 3 */ EQUIP_VALUE_SHIELD_MAX
} EquipValueShield;

typedef enum {
    /* 0 */ EQUIP_VALUE_TUNIC_NONE,
    /* 1 */ EQUIP_VALUE_TUNIC_KOKIRI,
    /* 2 */ EQUIP_VALUE_TUNIC_GORON,
    /* 3 */ EQUIP_VALUE_TUNIC_ZORA,
    /* 4 */ EQUIP_VALUE_TUNIC_MAX
} EquipValueTunic; // Remnant of OoT

typedef enum {
    /* 0 */ UPG_QUIVER,
    /* 1 */ UPG_BOMB_BAG,
    /* 2 */ UPG_STRENGTH,
    /* 3 */ UPG_SCALE,
    /* 4 */ UPG_WALLET,
    /* 5 */ UPG_BULLET_BAG,
    /* 6 */ UPG_DEKU_STICKS,
    /* 7 */ UPG_DEKU_NUTS
} UpgradeType;

typedef enum {
    /* 0x00 */ QUEST_REMAINS_ODOLWA,
    /* 0x01 */ QUEST_REMAINS_GOHT,
    /* 0x02 */ QUEST_REMAINS_GYORG,
    /* 0x03 */ QUEST_REMAINS_TWINMOLD,
    /* 0x04 */ QUEST_SHIELD,
    /* 0x05 */ QUEST_SWORD,
    /* 0x06 */ QUEST_SONG_SONATA,
    /* 0x07 */ QUEST_SONG_LULLABY,
    /* 0x08 */ QUEST_SONG_BOSSA_NOVA,
    /* 0x09 */ QUEST_SONG_ELEGY,
    /* 0x0A */ QUEST_SONG_OATH,
    /* 0x0B */ QUEST_SONG_SARIA,
    /* 0x0C */ QUEST_SONG_TIME,
    /* 0x0D */ QUEST_SONG_HEALING,
    /* 0x0E */ QUEST_SONG_EPONA,
    /* 0x0F */ QUEST_SONG_SOARING,
    /* 0x10 */ QUEST_SONG_STORMS,
    /* 0x11 */ QUEST_SONG_SUN,
    /* 0x12 */ QUEST_BOMBERS_NOTEBOOK, // Obtained Bombers Notebook
    /* 0x13 */ QUEST_QUIVER,
    /* 0x14 */ QUEST_BOMB_BAG,
    /* 0x15 */ QUEST_SKULL_TOKEN,
    /* 0x16 */ QUEST_HEART_PIECE,  // for `pauseCtx->cursorPoint[PAUSE_QUEST]`
    /* 0x17 */ QUEST_17, // Used in a conditional for quest cursors
    /* 0x18 */ QUEST_SONG_LULLABY_INTRO,
    /* 0x19 */ QUEST_PICTOGRAPH, // A photo from the pictograph box is saved
    /* 0x1C */ QUEST_HEART_PIECE_COUNT = 0x1C
} QuestItem;

typedef enum {
    /* -1 */ DUNGEON_NONE = -1,
    /*  0 */ DUNGEON_BOSS_KEY,
    /*  1 */ DUNGEON_COMPASS,
    /*  2 */ DUNGEON_MAP,
    /*  3 */ DUNGEON_STRAY_FAIRIES,
    /*  4 */ DUNGEON_FLOOR_INDEX_4, // Top Floor
    /*  5 */ DUNGEON_FLOOR_INDEX_3,
    /*  6 */ DUNGEON_FLOOR_INDEX_2,
    /*  7 */ DUNGEON_FLOOR_INDEX_1,
    /*  8 */ DUNGEON_FLOOR_INDEX_0 // Bottom Floor
} DungeonItem;

typedef int ItemId;

#define BOTTLE_FIRST 0
#define BOTTLE_MAX 6

typedef int GetItemId;
typedef enum GetItemDrawId {
    /*   -1 */ GID_NONE = -1,
    /* 0x00 */ GID_BOTTLE,
    /* 0x01 */ GID_KEY_SMALL,
    /* 0x02 */ GID_MASK_KAMARO,
    /* 0x03 */ GID_MASK_COUPLE,
    /* 0x04 */ GID_04,
    /* 0x05 */ GID_05,
    /* 0x06 */ GID_06,
    /* 0x07 */ GID_07,
    /* 0x08 */ GID_RECOVERY_HEART,
    /* 0x09 */ GID_KEY_BOSS,
    /* 0x0A */ GID_COMPASS,
    /* 0x0B */ GID_BOMBERS_NOTEBOOK,
    /* 0x0C */ GID_MASK_STONE,
    /* 0x0D */ GID_MASK_KAFEIS_MASK,
    /* 0x0E */ GID_MASK_CIRCUS_LEADER,
    /* 0x0F */ GID_MASK_BREMEN,
    /* 0x10 */ GID_MASK_ALL_NIGHT,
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
    /* 0x1C */ GID_MAGIC_JAR_SMALL,
    /* 0x1D */ GID_MAGIC_JAR_BIG,
    /* 0x1E */ GID_BOMB,
    /* 0x1F */ GID_STONE_OF_AGONY,
    /* 0x20 */ GID_WALLET_ADULT,
    /* 0x21 */ GID_WALLET_GIANT,
    /* 0x22 */ GID_MASK_DON_GERO,
    /* 0x23 */ GID_ARROWS_SMALL,
    /* 0x24 */ GID_ARROWS_MEDIUM,
    /* 0x25 */ GID_ARROWS_LARGE,
    /* 0x26 */ GID_BOMBCHU,
    /* 0x27 */ GID_SHIELD_HERO,
    /* 0x28 */ GID_HOOKSHOT,
    /* 0x29 */ GID_29,
    /* 0x2A */ GID_OCARINA,
    /* 0x2B */ GID_MILK,
    /* 0x2C */ GID_MASK_KEATON,
    /* 0x2D */ GID_TINGLE_MAP,
    /* 0x2E */ GID_BOW,
    /* 0x2F */ GID_LENS,
    /* 0x30 */ GID_POTION_GREEN,
    /* 0x31 */ GID_POTION_RED,
    /* 0x32 */ GID_POTION_BLUE,
    /* 0x33 */ GID_SHIELD_MIRROR,
    /* 0x34 */ GID_MAGIC_BEANS,
    /* 0x35 */ GID_FISH,
    /* 0x36 */ GID_LETTER_MAMA,
    /* 0x37 */ GID_37,
    /* 0x38 */ GID_SWORD_BGS,
    /* 0x39 */ GID_MASK_SUN,
    /* 0x3A */ GID_MASK_BLAST,
    /* 0x3B */ GID_FAIRY,
    /* 0x3C */ GID_MASK_SCENTS,
    /* 0x3D */ GID_MASK_CAPTAIN,
    /* 0x3E */ GID_MASK_BUNNY,
    /* 0x3F */ GID_MASK_TRUTH,
    /* 0x40 */ GID_DEED_SWAMP,
    /* 0x41 */ GID_DEED_MOUNTAIN,
    /* 0x42 */ GID_RUPEE_HUGE,
    /* 0x43 */ GID_DEED_OCEAN,
    /* 0x44 */ GID_MASK_GORON,
    /* 0x45 */ GID_MASK_ZORA,
    /* 0x46 */ GID_46,
    /* 0x47 */ GID_ARROW_FIRE,
    /* 0x48 */ GID_ARROW_ICE,
    /* 0x49 */ GID_ARROW_LIGHT,
    /* 0x4A */ GID_SKULL_TOKEN,
    /* 0x4B */ GID_BUG,
    /* 0x4C */ GID_4C,
    /* 0x4D */ GID_POE,
    /* 0x4E */ GID_FAIRY_2,
    /* 0x4F */ GID_RUPEE_GREEN,
    /* 0x50 */ GID_RUPEE_BLUE,
    /* 0x51 */ GID_RUPEE_RED,
    /* 0x52 */ GID_BIG_POE,
    /* 0x53 */ GID_RUPEE_PURPLE,
    /* 0x54 */ GID_RUPEE_SILVER,
    /* 0x55 */ GID_SWORD_KOKIRI,
    /* 0x56 */ GID_SKULL_TOKEN_2,
    /* 0x57 */ GID_57,
    /* 0x58 */ GID_ZORA_EGG,
    /* 0x59 */ GID_MOONS_TEAR,
    /* 0x5A */ GID_DEED_LAND,
    /* 0x5B */ GID_MASK_DEKU,
    /* 0x5C */ GID_REMAINS_ODOLWA,
    /* 0x5D */ GID_POWDER_KEG,
    /* 0x5E */ GID_GOLD_DUST,
    /* 0x5F */ GID_SEAHORSE,
    /* 0x60 */ GID_60,
    /* 0x61 */ GID_HYLIAN_LOACH,
    /* 0x62 */ GID_SEAHORSE_CAUGHT,
    /* 0x63 */ GID_REMAINS_GOHT,
    /* 0x64 */ GID_REMAINS_GYORG,
    /* 0x65 */ GID_REMAINS_TWINMOLD,
    /* 0x66 */ GID_SWORD_RAZOR,
    /* 0x67 */ GID_SWORD_GILDED,
    /* 0x68 */ GID_SWORD_GREAT_FAIRY,
    /* 0x69 */ GID_MASK_GARO,
    /* 0x6A */ GID_MASK_GREAT_FAIRY,
    /* 0x6B */ GID_MASK_GIBDO,
    /* 0x6C */ GID_ROOM_KEY,
    /* 0x6D */ GID_LETTER_TO_KAFEI,
    /* 0x6E */ GID_PENDANT_OF_MEMORIES,
    /* 0x6F */ GID_MUSHROOM,
    /* 0x70 */ GID_MASK_ROMANI,
    /* 0x71 */ GID_MASK_POSTMAN,
    /* 0x72 */ GID_MASK_GIANT,
    /* 0x73 */ GID_CHATEAU,
    /* 0x74 */ GID_PICTOGRAPH_BOX,
    /* 0x75 */ GID_MASK_FIERCE_DEITY,
    /* 0x76 */ GID_MAX
} GetItemDrawId;

#endif
