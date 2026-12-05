#ifndef COMBO_ITEM_H
#define COMBO_ITEM_H

#include <PR/ultratypes.h>
#include <combo/gi.h>

/* Items */
#define ITEM_OOT_DEKU_STICK                             0x00
#define ITEM_OOT_DEKU_NUT                               0x01
#define ITEM_OOT_BOMB                                   0x02
#define ITEM_OOT_BOW                                    0x03
#define ITEM_OOT_ARROW_FIRE                             0x04
#define ITEM_OOT_DINS_FIRE                              0x05
#define ITEM_OOT_SLINGSHOT                              0x06
#define ITEM_OOT_OCARINA_FAIRY                          0x07
#define ITEM_OOT_OCARINA_OF_TIME                        0x08
#define ITEM_OOT_BOMBCHU                                0x09
#define ITEM_OOT_HOOKSHOT                               0x0A
#define ITEM_OOT_LONGSHOT                               0x0B
#define ITEM_OOT_ARROW_ICE                              0x0C
#define ITEM_OOT_FARORES_WIND                           0x0D
#define ITEM_OOT_BOOMERANG                              0x0E
#define ITEM_OOT_LENS_OF_TRUTH                          0x0F
#define ITEM_OOT_MAGIC_BEAN                             0x10
#define ITEM_OOT_HAMMER                                 0x11
#define ITEM_OOT_ARROW_LIGHT                            0x12
#define ITEM_OOT_NAYRUS_LOVE                            0x13
#define ITEM_OOT_BOTTLE_EMPTY                           0x14
#define ITEM_OOT_BOTTLE_POTION_RED                      0x15
#define ITEM_OOT_BOTTLE_POTION_GREEN                    0x16
#define ITEM_OOT_BOTTLE_POTION_BLUE                     0x17
#define ITEM_OOT_BOTTLE_FAIRY                           0x18
#define ITEM_OOT_BOTTLE_FISH                            0x19
#define ITEM_OOT_BOTTLE_MILK_FULL                       0x1A
#define ITEM_OOT_BOTTLE_RUTOS_LETTER                    0x1B
#define ITEM_OOT_BOTTLE_BLUE_FIRE                       0x1C
#define ITEM_OOT_BOTTLE_BUG                             0x1D
#define ITEM_OOT_BOTTLE_BIG_POE                         0x1E
#define ITEM_OOT_BOTTLE_MILK_HALF                       0x1F
#define ITEM_OOT_BOTTLE_POE                             0x20
#define ITEM_OOT_WEIRD_EGG                              0x21
#define ITEM_OOT_CHICKEN                                0x22
#define ITEM_OOT_ZELDAS_LETTER                          0x23
#define ITEM_OOT_MASK_KEATON                            0x24
#define ITEM_OOT_MASK_SKULL                             0x25
#define ITEM_OOT_MASK_SPOOKY                            0x26
#define ITEM_OOT_MASK_BUNNY_HOOD                        0x27
#define ITEM_OOT_MASK_GORON                             0x28
#define ITEM_OOT_MASK_ZORA                              0x29
#define ITEM_OOT_MASK_GERUDO                            0x2A
#define ITEM_OOT_MASK_TRUTH                             0x2B
#define ITEM_OOT_SOLD_OUT                               0x2C
#define ITEM_OOT_POCKET_EGG                             0x2D
#define ITEM_OOT_POCKET_CUCCO                           0x2E
#define ITEM_OOT_COJIRO                                 0x2F
#define ITEM_OOT_ODD_MUSHROOM                           0x30
#define ITEM_OOT_ODD_POTION                             0x31
#define ITEM_OOT_POACHERS_SAW                           0x32
#define ITEM_OOT_BROKEN_GORONS_SWORD                    0x33
#define ITEM_OOT_PRESCRIPTION                           0x34
#define ITEM_OOT_EYEBALL_FROG                           0x35
#define ITEM_OOT_EYE_DROPS                              0x36
#define ITEM_OOT_CLAIM_CHECK                            0x37
#define ITEM_OOT_BOW_FIRE                               0x38
#define ITEM_OOT_BOW_ICE                                0x39
#define ITEM_OOT_BOW_LIGHT                              0x3A
#define ITEM_OOT_SWORD_KOKIRI                           0x3B
#define ITEM_OOT_SWORD_MASTER                           0x3C
#define ITEM_OOT_SWORD_BIGGORON                         0x3D
#define ITEM_OOT_SHIELD_DEKU                            0x3E
#define ITEM_OOT_SHIELD_HYLIAN                          0x3F
#define ITEM_OOT_SHIELD_MIRROR                          0x40
#define ITEM_OOT_TUNIC_KOKIRI                           0x41
#define ITEM_OOT_TUNIC_GORON                            0x42
#define ITEM_OOT_TUNIC_ZORA                             0x43
#define ITEM_OOT_BOOTS_KOKIRI                           0x44
#define ITEM_OOT_BOOTS_IRON                             0x45
#define ITEM_OOT_BOOTS_HOVER                            0x46
#define ITEM_OOT_BULLET_BAG_30                          0x47
#define ITEM_OOT_BULLET_BAG_40                          0x48
#define ITEM_OOT_BULLET_BAG_50                          0x49
#define ITEM_OOT_QUIVER_30                              0x4A
#define ITEM_OOT_QUIVER_40                              0x4B
#define ITEM_OOT_QUIVER_50                              0x4C
#define ITEM_OOT_BOMB_BAG_20                            0x4D
#define ITEM_OOT_BOMB_BAG_30                            0x4E
#define ITEM_OOT_BOMB_BAG_40                            0x4F
#define ITEM_OOT_STRENGTH_GORONS_BRACELET               0x50
#define ITEM_OOT_STRENGTH_SILVER_GAUNTLETS              0x51
#define ITEM_OOT_STRENGTH_GOLD_GAUNTLETS                0x52
#define ITEM_OOT_SCALE_SILVER                           0x53
#define ITEM_OOT_SCALE_GOLDEN                           0x54
#define ITEM_OOT_GIANTS_KNIFE                           0x55
#define ITEM_OOT_ADULTS_WALLET                          0x56
#define ITEM_OOT_GIANTS_WALLET                          0x57
#define ITEM_OOT_DEKU_SEEDS                             0x58
#define ITEM_OOT_FISHING_POLE                           0x59
#define ITEM_OOT_SONG_MINUET                            0x5A
#define ITEM_OOT_SONG_BOLERO                            0x5B
#define ITEM_OOT_SONG_SERENADE                          0x5C
#define ITEM_OOT_SONG_REQUIEM                           0x5D
#define ITEM_OOT_SONG_NOCTURNE                          0x5E
#define ITEM_OOT_SONG_PRELUDE                           0x5F
#define ITEM_OOT_SONG_LULLABY                           0x60
#define ITEM_OOT_SONG_EPONA                             0x61
#define ITEM_OOT_SONG_SARIA                             0x62
#define ITEM_OOT_SONG_SUN                               0x63
#define ITEM_OOT_SONG_TIME                              0x64
#define ITEM_OOT_SONG_STORMS                            0x65
#define ITEM_OOT_MEDALLION_FOREST                       0x66
#define ITEM_OOT_MEDALLION_FIRE                         0x67
#define ITEM_OOT_MEDALLION_WATER                        0x68
#define ITEM_OOT_MEDALLION_SPIRIT                       0x69
#define ITEM_OOT_MEDALLION_SHADOW                       0x6A
#define ITEM_OOT_MEDALLION_LIGHT                        0x6B
#define ITEM_OOT_KOKIRI_EMERALD                         0x6C
#define ITEM_OOT_GORON_RUBY                             0x6D
#define ITEM_OOT_ZORA_SAPPHIRE                          0x6E
#define ITEM_OOT_STONE_OF_AGONY                         0x6F
#define ITEM_OOT_GERUDOS_CARD                           0x70
#define ITEM_OOT_SKULL_TOKEN                            0x71
#define ITEM_OOT_HEART_CONTAINER                        0x72
#define ITEM_OOT_HEART_PIECE                            0x73
#define ITEM_OOT_DUNGEON_BOSS_KEY                       0x74
#define ITEM_OOT_DUNGEON_COMPASS                        0x75
#define ITEM_OOT_DUNGEON_MAP                            0x76
#define ITEM_OOT_SMALL_KEY                              0x77
#define ITEM_OOT_MAGIC_JAR_SMALL                        0x78
#define ITEM_OOT_MAGIC_JAR_BIG                          0x79
#define ITEM_OOT_HEART_PIECE_2                          0x7A
#define ITEM_OOT_INVALID_1                              0x7B
#define ITEM_OOT_INVALID_2                              0x7C
#define ITEM_OOT_INVALID_3                              0x7D
#define ITEM_OOT_INVALID_4                              0x7E
#define ITEM_OOT_INVALID_5                              0x7F
#define ITEM_OOT_INVALID_6                              0x80
#define ITEM_OOT_INVALID_7                              0x81
#define ITEM_OOT_MILK                                   0x82
#define ITEM_OOT_RECOVERY_HEART                         0x83
#define ITEM_OOT_RUPEE_GREEN                            0x84
#define ITEM_OOT_RUPEE_BLUE                             0x85
#define ITEM_OOT_RUPEE_RED                              0x86
#define ITEM_OOT_RUPEE_PURPLE                           0x87
#define ITEM_OOT_RUPEE_GOLD                             0x88
#define ITEM_OOT_INVALID_8                              0x89
#define ITEM_OOT_DEKU_STICKS_5                          0x8A
#define ITEM_OOT_DEKU_STICKS_10                         0x8B
#define ITEM_OOT_DEKU_NUTS_5                            0x8C
#define ITEM_OOT_DEKU_NUTS_10                           0x8D
#define ITEM_OOT_BOMBS_5                                0x8E
#define ITEM_OOT_BOMBS_10                               0x8F
#define ITEM_OOT_BOMBS_20                               0x90
#define ITEM_OOT_BOMBS_30                               0x91
#define ITEM_OOT_ARROWS_5                               0x92
#define ITEM_OOT_ARROWS_10                              0x93
#define ITEM_OOT_ARROWS_30                              0x94
#define ITEM_OOT_DEKU_SEEDS_30                          0x95
#define ITEM_OOT_BOMBCHUS_5                             0x96
#define ITEM_OOT_BOMBCHUS_20                            0x97
#define ITEM_OOT_DEKU_STICK_UPGRADE_20                  0x98
#define ITEM_OOT_DEKU_STICK_UPGRADE_30                  0x99
#define ITEM_OOT_DEKU_NUT_UPGRADE_30                    0x9A
#define ITEM_OOT_DEKU_NUT_UPGRADE_40                    0x9B

#if defined(__OOT__)
#define ITEM_DEKU_STICK                   ITEM_OOT_DEKU_STICK
#define ITEM_DEKU_NUT                     ITEM_OOT_DEKU_NUT
#define ITEM_BOMB                         ITEM_OOT_BOMB
#define ITEM_BOW                          ITEM_OOT_BOW
#define ITEM_ARROW_FIRE                   ITEM_OOT_ARROW_FIRE
#define ITEM_DINS_FIRE                    ITEM_OOT_DINS_FIRE
#define ITEM_SLINGSHOT                    ITEM_OOT_SLINGSHOT
#define ITEM_OCARINA_FAIRY                ITEM_OOT_OCARINA_FAIRY
#define ITEM_OCARINA_OF_TIME              ITEM_OOT_OCARINA_OF_TIME
#define ITEM_BOMBCHU                      ITEM_OOT_BOMBCHU
#define ITEM_HOOKSHOT                     ITEM_OOT_HOOKSHOT
#define ITEM_LONGSHOT                     ITEM_OOT_LONGSHOT
#define ITEM_ARROW_ICE                    ITEM_OOT_ARROW_ICE
#define ITEM_FARORES_WIND                 ITEM_OOT_FARORES_WIND
#define ITEM_BOOMERANG                    ITEM_OOT_BOOMERANG
#define ITEM_LENS_OF_TRUTH                ITEM_OOT_LENS_OF_TRUTH
#define ITEM_MAGIC_BEAN                   ITEM_OOT_MAGIC_BEAN
#define ITEM_HAMMER                       ITEM_OOT_HAMMER
#define ITEM_ARROW_LIGHT                  ITEM_OOT_ARROW_LIGHT
#define ITEM_NAYRUS_LOVE                  ITEM_OOT_NAYRUS_LOVE
#define ITEM_BOTTLE_EMPTY                 ITEM_OOT_BOTTLE_EMPTY
#define ITEM_BOTTLE_POTION_RED            ITEM_OOT_BOTTLE_POTION_RED
#define ITEM_BOTTLE_POTION_GREEN          ITEM_OOT_BOTTLE_POTION_GREEN
#define ITEM_BOTTLE_POTION_BLUE           ITEM_OOT_BOTTLE_POTION_BLUE
#define ITEM_BOTTLE_FAIRY                 ITEM_OOT_BOTTLE_FAIRY
#define ITEM_BOTTLE_FISH                  ITEM_OOT_BOTTLE_FISH
#define ITEM_BOTTLE_MILK_FULL             ITEM_OOT_BOTTLE_MILK_FULL
#define ITEM_BOTTLE_RUTOS_LETTER          ITEM_OOT_BOTTLE_RUTOS_LETTER
#define ITEM_BOTTLE_BLUE_FIRE             ITEM_OOT_BOTTLE_BLUE_FIRE
#define ITEM_BOTTLE_BUG                   ITEM_OOT_BOTTLE_BUG
#define ITEM_BOTTLE_BIG_POE               ITEM_OOT_BOTTLE_BIG_POE
#define ITEM_BOTTLE_MILK_HALF             ITEM_OOT_BOTTLE_MILK_HALF
#define ITEM_BOTTLE_POE                   ITEM_OOT_BOTTLE_POE
#define ITEM_WEIRD_EGG                    ITEM_OOT_WEIRD_EGG
#define ITEM_CHICKEN                      ITEM_OOT_CHICKEN
#define ITEM_ZELDAS_LETTER                ITEM_OOT_ZELDAS_LETTER
#define ITEM_MASK_KEATON                  ITEM_OOT_MASK_KEATON
#define ITEM_MASK_SKULL                   ITEM_OOT_MASK_SKULL
#define ITEM_MASK_SPOOKY                  ITEM_OOT_MASK_SPOOKY
#define ITEM_MASK_BUNNY_HOOD              ITEM_OOT_MASK_BUNNY_HOOD
#define ITEM_MASK_GORON                   ITEM_OOT_MASK_GORON
#define ITEM_MASK_ZORA                    ITEM_OOT_MASK_ZORA
#define ITEM_MASK_GERUDO                  ITEM_OOT_MASK_GERUDO
#define ITEM_MASK_TRUTH                   ITEM_OOT_MASK_TRUTH
#define ITEM_SOLD_OUT                     ITEM_OOT_SOLD_OUT
#define ITEM_POCKET_EGG                   ITEM_OOT_POCKET_EGG
#define ITEM_POCKET_CUCCO                 ITEM_OOT_POCKET_CUCCO
#define ITEM_COJIRO                       ITEM_OOT_COJIRO
#define ITEM_ODD_MUSHROOM                 ITEM_OOT_ODD_MUSHROOM
#define ITEM_ODD_POTION                   ITEM_OOT_ODD_POTION
#define ITEM_POACHERS_SAW                 ITEM_OOT_POACHERS_SAW
#define ITEM_BROKEN_GORONS_SWORD          ITEM_OOT_BROKEN_GORONS_SWORD
#define ITEM_PRESCRIPTION                 ITEM_OOT_PRESCRIPTION
#define ITEM_EYEBALL_FROG                 ITEM_OOT_EYEBALL_FROG
#define ITEM_EYE_DROPS                    ITEM_OOT_EYE_DROPS
#define ITEM_CLAIM_CHECK                  ITEM_OOT_CLAIM_CHECK
#define ITEM_BOW_FIRE                     ITEM_OOT_BOW_FIRE
#define ITEM_BOW_ICE                      ITEM_OOT_BOW_ICE
#define ITEM_BOW_LIGHT                    ITEM_OOT_BOW_LIGHT
#define ITEM_SWORD_KOKIRI                 ITEM_OOT_SWORD_KOKIRI
#define ITEM_SWORD_MASTER                 ITEM_OOT_SWORD_MASTER
#define ITEM_SWORD_BIGGORON               ITEM_OOT_SWORD_BIGGORON
#define ITEM_SHIELD_DEKU                  ITEM_OOT_SHIELD_DEKU
#define ITEM_SHIELD_HYLIAN                ITEM_OOT_SHIELD_HYLIAN
#define ITEM_SHIELD_MIRROR                ITEM_OOT_SHIELD_MIRROR
#define ITEM_TUNIC_KOKIRI                 ITEM_OOT_TUNIC_KOKIRI
#define ITEM_TUNIC_GORON                  ITEM_OOT_TUNIC_GORON
#define ITEM_TUNIC_ZORA                   ITEM_OOT_TUNIC_ZORA
#define ITEM_BOOTS_KOKIRI                 ITEM_OOT_BOOTS_KOKIRI
#define ITEM_BOOTS_IRON                   ITEM_OOT_BOOTS_IRON
#define ITEM_BOOTS_HOVER                  ITEM_OOT_BOOTS_HOVER
#define ITEM_BULLET_BAG_30                ITEM_OOT_BULLET_BAG_30
#define ITEM_BULLET_BAG_40                ITEM_OOT_BULLET_BAG_40
#define ITEM_BULLET_BAG_50                ITEM_OOT_BULLET_BAG_50
#define ITEM_QUIVER_30                    ITEM_OOT_QUIVER_30
#define ITEM_QUIVER_40                    ITEM_OOT_QUIVER_40
#define ITEM_QUIVER_50                    ITEM_OOT_QUIVER_50
#define ITEM_BOMB_BAG_20                  ITEM_OOT_BOMB_BAG_20
#define ITEM_BOMB_BAG_30                  ITEM_OOT_BOMB_BAG_30
#define ITEM_BOMB_BAG_40                  ITEM_OOT_BOMB_BAG_40
#define ITEM_STRENGTH_GORONS_BRACELET     ITEM_OOT_STRENGTH_GORONS_BRACELET
#define ITEM_STRENGTH_SILVER_GAUNTLETS    ITEM_OOT_STRENGTH_SILVER_GAUNTLETS
#define ITEM_STRENGTH_GOLD_GAUNTLETS      ITEM_OOT_STRENGTH_GOLD_GAUNTLETS
#define ITEM_SCALE_SILVER                 ITEM_OOT_SCALE_SILVER
#define ITEM_SCALE_GOLDEN                 ITEM_OOT_SCALE_GOLDEN
#define ITEM_GIANTS_KNIFE                 ITEM_OOT_GIANTS_KNIFE
#define ITEM_ADULTS_WALLET                ITEM_OOT_ADULTS_WALLET
#define ITEM_GIANTS_WALLET                ITEM_OOT_GIANTS_WALLET
#define ITEM_DEKU_SEEDS                   ITEM_OOT_DEKU_SEEDS
#define ITEM_FISHING_POLE                 ITEM_OOT_FISHING_POLE
#define ITEM_SONG_MINUET                  ITEM_OOT_SONG_MINUET
#define ITEM_SONG_BOLERO                  ITEM_OOT_SONG_BOLERO
#define ITEM_SONG_SERENADE                ITEM_OOT_SONG_SERENADE
#define ITEM_SONG_REQUIEM                 ITEM_OOT_SONG_REQUIEM
#define ITEM_SONG_NOCTURNE                ITEM_OOT_SONG_NOCTURNE
#define ITEM_SONG_PRELUDE                 ITEM_OOT_SONG_PRELUDE
#define ITEM_SONG_LULLABY                 ITEM_OOT_SONG_LULLABY
#define ITEM_SONG_EPONA                   ITEM_OOT_SONG_EPONA
#define ITEM_SONG_SARIA                   ITEM_OOT_SONG_SARIA
#define ITEM_SONG_SUN                     ITEM_OOT_SONG_SUN
#define ITEM_SONG_TIME                    ITEM_OOT_SONG_TIME
#define ITEM_SONG_STORMS                  ITEM_OOT_SONG_STORMS
#define ITEM_MEDALLION_FOREST             ITEM_OOT_MEDALLION_FOREST
#define ITEM_MEDALLION_FIRE               ITEM_OOT_MEDALLION_FIRE
#define ITEM_MEDALLION_WATER              ITEM_OOT_MEDALLION_WATER
#define ITEM_MEDALLION_SPIRIT             ITEM_OOT_MEDALLION_SPIRIT
#define ITEM_MEDALLION_SHADOW             ITEM_OOT_MEDALLION_SHADOW
#define ITEM_MEDALLION_LIGHT              ITEM_OOT_MEDALLION_LIGHT
#define ITEM_KOKIRI_EMERALD               ITEM_OOT_KOKIRI_EMERALD
#define ITEM_GORON_RUBY                   ITEM_OOT_GORON_RUBY
#define ITEM_ZORA_SAPPHIRE                ITEM_OOT_ZORA_SAPPHIRE
#define ITEM_STONE_OF_AGONY               ITEM_OOT_STONE_OF_AGONY
#define ITEM_GERUDOS_CARD                 ITEM_OOT_GERUDOS_CARD
#define ITEM_SKULL_TOKEN                  ITEM_OOT_SKULL_TOKEN
#define ITEM_HEART_CONTAINER              ITEM_OOT_HEART_CONTAINER
#define ITEM_HEART_PIECE                  ITEM_OOT_HEART_PIECE
#define ITEM_DUNGEON_BOSS_KEY             ITEM_OOT_DUNGEON_BOSS_KEY
#define ITEM_DUNGEON_COMPASS              ITEM_OOT_DUNGEON_COMPASS
#define ITEM_DUNGEON_MAP                  ITEM_OOT_DUNGEON_MAP
#define ITEM_SMALL_KEY                    ITEM_OOT_SMALL_KEY
#define ITEM_MAGIC_JAR_SMALL              ITEM_OOT_MAGIC_JAR_SMALL
#define ITEM_MAGIC_JAR_BIG                ITEM_OOT_MAGIC_JAR_BIG
#define ITEM_HEART_PIECE_2                ITEM_OOT_HEART_PIECE_2
#define ITEM_INVALID_1                    ITEM_OOT_INVALID_1
#define ITEM_INVALID_2                    ITEM_OOT_INVALID_2
#define ITEM_INVALID_3                    ITEM_OOT_INVALID_3
#define ITEM_INVALID_4                    ITEM_OOT_INVALID_4
#define ITEM_INVALID_5                    ITEM_OOT_INVALID_5
#define ITEM_INVALID_6                    ITEM_OOT_INVALID_6
#define ITEM_INVALID_7                    ITEM_OOT_INVALID_7
#define ITEM_MILK                         ITEM_OOT_MILK
#define ITEM_RECOVERY_HEART               ITEM_OOT_RECOVERY_HEART
#define ITEM_RUPEE_GREEN                  ITEM_OOT_RUPEE_GREEN
#define ITEM_RUPEE_BLUE                   ITEM_OOT_RUPEE_BLUE
#define ITEM_RUPEE_RED                    ITEM_OOT_RUPEE_RED
#define ITEM_RUPEE_PURPLE                 ITEM_OOT_RUPEE_PURPLE
#define ITEM_RUPEE_GOLD                   ITEM_OOT_RUPEE_GOLD
#define ITEM_INVALID_8                    ITEM_OOT_INVALID_8
#define ITEM_DEKU_STICKS_5                ITEM_OOT_DEKU_STICKS_5
#define ITEM_DEKU_STICKS_10               ITEM_OOT_DEKU_STICKS_10
#define ITEM_DEKU_NUTS_5                  ITEM_OOT_DEKU_NUTS_5
#define ITEM_DEKU_NUTS_10                 ITEM_OOT_DEKU_NUTS_10
#define ITEM_BOMBS_5                      ITEM_OOT_BOMBS_5
#define ITEM_BOMBS_10                     ITEM_OOT_BOMBS_10
#define ITEM_BOMBS_20                     ITEM_OOT_BOMBS_20
#define ITEM_BOMBS_30                     ITEM_OOT_BOMBS_30
#define ITEM_ARROWS_5                     ITEM_OOT_ARROWS_5
#define ITEM_ARROWS_10                    ITEM_OOT_ARROWS_10
#define ITEM_ARROWS_30                    ITEM_OOT_ARROWS_30
#define ITEM_DEKU_SEEDS_30                ITEM_OOT_DEKU_SEEDS_30
#define ITEM_BOMBCHUS_5                   ITEM_OOT_BOMBCHUS_5
#define ITEM_BOMBCHUS_20                  ITEM_OOT_BOMBCHUS_20
#define ITEM_DEKU_STICK_UPGRADE_20        ITEM_OOT_DEKU_STICK_UPGRADE_20
#define ITEM_DEKU_STICK_UPGRADE_30        ITEM_OOT_DEKU_STICK_UPGRADE_30
#define ITEM_DEKU_NUT_UPGRADE_30          ITEM_OOT_DEKU_NUT_UPGRADE_30
#define ITEM_DEKU_NUT_UPGRADE_40          ITEM_OOT_DEKU_NUT_UPGRADE_40
#endif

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
#define SLOT_MM_MASK_KAFEIS_MASK        0x26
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

void Item_Override(ItemOverride* o, const ItemQuery* q);

#endif
