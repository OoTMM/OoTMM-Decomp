#include <z64.h>
#include <combo/save.h>
#include <combo/item.h>
#include <combo/inventory.h>
#include <combo/config.h>
#include <combo/util.h>

typedef int (*ItemAddFunc)(PlayState* play, s16 gi, u16 param);

int ItemAdd_RupeesOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_RupeesMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_WalletOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_WalletMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BombsOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BombsMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_NutsOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_NutsMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_NutsUpgradeOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BombchuOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BombchuMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_ArrowsOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_ArrowsMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BowOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BowMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SeedsOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SlingshotOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_NormalOot(PlayState* play, s16 gi, u16 param)
{
    gOotSave.info.inventory.items[gItemSlotsOot[param]] = param;
    return 0;
}

int ItemAdd_NormalMm(PlayState* play, s16 gi, u16 param)
{
    gMmSave.saveInfo.inventory.items[gItemSlotsMm[param]] = param;
    return 0;
}

int ItemAdd_SticksOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SticksMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SticksUpgradeOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_HookshotOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_HookshotMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_TradeOotChild(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_TradeOotAdult(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_TradeMm1(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_TradeMm2(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_TradeMm3(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_OcarinaOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_OcarinaMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BottleNewOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BottleRefillOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BottleNewMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BottleRefillMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BeansOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BeansMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SwordOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_ChildSwordMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BombBagOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BombBagMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_ShieldOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_ShieldMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_Tunic(PlayState* play, s16 gi, u16 param)
{
    gOotSave.info.inventory.tunics |= (1 << (param - 1));
    return 0;
}

int ItemAdd_Boots(PlayState* play, s16 gi, u16 param)
{
    gOotSave.info.inventory.boots |= (1 << (param - 1));
    return 0;
}

int ItemAdd_StrengthOot(PlayState* play, s16 gi, u16 param)
{
    if (param > gOotSave.info.inventory.strength)
        gOotSave.info.inventory.strength = param;
    return 0;
}

int ItemAdd_ScaleOot(PlayState* play, s16 gi, u16 param)
{
    // TODO: Handle broze scale
    param--;
    if (param > gOotSave.info.inventory.dive)
        gOotSave.info.inventory.dive = param;
    return 0;
}

int ItemAdd_QuestOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_QuestMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_HeartOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_HeartMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_DefenseUpgradeOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_DefenseUpgradeMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_HeartPieceOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_HeartPieceMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SmallKeyOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SmallKeyMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_KeyRingOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_KeyRingMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SkeletonKeyOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SkeletonKeyMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BossKeyOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BossKeyMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_CompassOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_CompassMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_MapOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_MapMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SilverRupee(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SilverPouch(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_MagicalRupee(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_GsToken(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_GsTokenSwamp(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_GsTokenOcean(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_MagicUpgradeOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_MagicUpgradeMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_StrayFairy(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_Triforce(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_Coin(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_ButtonOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_ButtonMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_KegMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SpinUpgradeMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SoulOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SoulMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_PondFish(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_WorldMap(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_Owl(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_MagicOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_MagicMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BombchuBagOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BombchuBagMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BigFairyOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_BigFairyMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_ScaleMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_StrengthMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_ClockMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_Endgame(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_ElegyOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SwordExtraOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_GFSHammer(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_PictoBoom(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SticksUpgradeMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_NutsUpgradeMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_StoneAgonyMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SpinUpgradeOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_Trap(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SongNote(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_TranscendentFairy(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SongHealingOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SongSoaringOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SongAwakeningOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SongGoronHalfOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SongGoronOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SongZoraOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SongOrderOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SongOotMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_GsTokenPlatinumOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_GsTokenPlatinumMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_KegOot(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_HammerGFS(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_OotRustyKey(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_MmRustyKey(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SlingshotMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SeedsMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_StoneGerudoSkullMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_GibdoSpookyMm(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_FierceDeityAdult(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

int ItemAdd_SaveFlag(PlayState* play, s16 gi, u16 param)
{
    // Dummy
    return 0;
}

static const ItemAddFunc kItemAddFuncs[] = {
    ItemAdd_RupeesOot,
    ItemAdd_RupeesMm,
    ItemAdd_WalletOot,
    ItemAdd_WalletMm,
    ItemAdd_BombsOot,
    ItemAdd_BombsMm,
    ItemAdd_NutsOot,
    ItemAdd_NutsMm,
    ItemAdd_NutsUpgradeOot,
    ItemAdd_BombchuOot,
    ItemAdd_BombchuMm,
    ItemAdd_ArrowsOot,
    ItemAdd_ArrowsMm,
    ItemAdd_BowOot,
    ItemAdd_BowMm,
    ItemAdd_SeedsOot,
    ItemAdd_SlingshotOot,
    ItemAdd_NormalOot,
    ItemAdd_NormalMm,
    ItemAdd_SticksOot,
    ItemAdd_SticksMm,
    ItemAdd_SticksUpgradeOot,
    ItemAdd_HookshotOot,
    ItemAdd_HookshotMm,
    ItemAdd_TradeOotChild,
    ItemAdd_TradeOotAdult,
    ItemAdd_TradeMm1,
    ItemAdd_TradeMm2,
    ItemAdd_TradeMm3,
    ItemAdd_OcarinaOot,
    ItemAdd_OcarinaMm,
    ItemAdd_BottleNewOot,
    ItemAdd_BottleRefillOot,
    ItemAdd_BottleNewMm,
    ItemAdd_BottleRefillMm,
    ItemAdd_BeansOot,
    ItemAdd_BeansMm,
    ItemAdd_SwordOot,
    ItemAdd_ChildSwordMm,
    ItemAdd_BombBagOot,
    ItemAdd_BombBagMm,
    ItemAdd_ShieldOot,
    ItemAdd_ShieldMm,
    ItemAdd_Tunic,
    ItemAdd_Boots,
    ItemAdd_StrengthOot,
    ItemAdd_ScaleOot,
    ItemAdd_QuestOot,
    ItemAdd_QuestMm,
    ItemAdd_HeartOot,
    ItemAdd_HeartMm,
    ItemAdd_DefenseUpgradeOot,
    ItemAdd_DefenseUpgradeMm,
    ItemAdd_HeartPieceOot,
    ItemAdd_HeartPieceMm,
    ItemAdd_SmallKeyOot,
    ItemAdd_SmallKeyMm,
    ItemAdd_KeyRingOot,
    ItemAdd_KeyRingMm,
    ItemAdd_SkeletonKeyOot,
    ItemAdd_SkeletonKeyMm,
    ItemAdd_BossKeyOot,
    ItemAdd_BossKeyMm,
    ItemAdd_CompassOot,
    ItemAdd_CompassMm,
    ItemAdd_MapOot,
    ItemAdd_MapMm,
    ItemAdd_SilverRupee,
    ItemAdd_SilverPouch,
    ItemAdd_MagicalRupee,
    ItemAdd_GsToken,
    ItemAdd_GsTokenSwamp,
    ItemAdd_GsTokenOcean,
    ItemAdd_MagicUpgradeOot,
    ItemAdd_MagicUpgradeMm,
    ItemAdd_StrayFairy,
    ItemAdd_Triforce,
    ItemAdd_Coin,
    ItemAdd_ButtonOot,
    ItemAdd_ButtonMm,
    ItemAdd_KegMm,
    ItemAdd_SpinUpgradeMm,
    ItemAdd_SoulOot,
    ItemAdd_SoulMm,
    ItemAdd_PondFish,
    ItemAdd_WorldMap,
    ItemAdd_Owl,
    ItemAdd_MagicOot,
    ItemAdd_MagicMm,
    ItemAdd_BombchuBagOot,
    ItemAdd_BombchuBagMm,
    ItemAdd_BigFairyOot,
    ItemAdd_BigFairyMm,
    ItemAdd_ScaleMm,
    ItemAdd_StrengthMm,
    ItemAdd_ClockMm,
    ItemAdd_Endgame,
    ItemAdd_ElegyOot,
    ItemAdd_SwordExtraOot,
    ItemAdd_GFSHammer,
    ItemAdd_PictoBoom,
    ItemAdd_SticksUpgradeMm,
    ItemAdd_NutsUpgradeMm,
    ItemAdd_StoneAgonyMm,
    ItemAdd_SpinUpgradeOot,
    ItemAdd_Trap,
    ItemAdd_SongNote,
    ItemAdd_TranscendentFairy,
    ItemAdd_SongHealingOot,
    ItemAdd_SongSoaringOot,
    ItemAdd_SongAwakeningOot,
    ItemAdd_SongGoronHalfOot,
    ItemAdd_SongGoronOot,
    ItemAdd_SongZoraOot,
    ItemAdd_SongOrderOot,
    ItemAdd_SongOotMm,
    ItemAdd_GsTokenPlatinumOot,
    ItemAdd_GsTokenPlatinumMm,
    ItemAdd_KegOot,
    ItemAdd_HammerGFS,
    ItemAdd_OotRustyKey,
    ItemAdd_MmRustyKey,
    ItemAdd_SlingshotMm,
    ItemAdd_SeedsMm,
    ItemAdd_StoneGerudoSkullMm,
    ItemAdd_GibdoSpookyMm,
    ItemAdd_FierceDeityAdult,
    ItemAdd_SaveFlag,
};

extern const u8 kGetItemAddFuncIndices[];
extern const u16 kGetItemAddFuncParams[];

static int Item_AddImpl(PlayState* play, s16 gi)
{
    ItemAddFunc func;
    int ret;
    u16 addParam;
    u8 index;

    index = kGetItemAddFuncIndices[gi - 1];
    addParam = kGetItemAddFuncParams[gi - 1];

    if (index == ITEMADD_NONE)
        return 0;

    func = kItemAddFuncs[index];
    ret = func(play, gi, addParam);

    return ret;
}

typedef struct
{
    u16 cfg;
    s16 gi;
    s16 gi2;
}
SharedItem;

/* Good for most purposes, doesn't work so well for items that can have cummulative effects like rupees */
static const SharedItem kSimpleSharedItems[] = {
    { CFG_SHARED_LENS, GI_OOT_LENS, GI_MM_LENS },
    { CFG_SHARED_MAGIC_ARROW_FIRE, GI_OOT_ARROW_FIRE, GI_MM_ARROW_FIRE },
    { CFG_SHARED_MAGIC_ARROW_ICE, GI_OOT_ARROW_ICE, GI_MM_ARROW_ICE },
    { CFG_SHARED_MAGIC_ARROW_LIGHT, GI_OOT_ARROW_LIGHT, GI_MM_ARROW_LIGHT },
    { CFG_SHARED_MASK_BUNNY, GI_OOT_MASK_BUNNY, GI_MM_MASK_BUNNY },
    { CFG_SHARED_MASK_TRUTH, GI_OOT_MASK_TRUTH, GI_MM_MASK_TRUTH },
    { CFG_SHARED_MASK_KEATON, GI_OOT_MASK_KEATON, GI_MM_MASK_KEATON },
    { CFG_SHARED_MASK_GORON, GI_OOT_MASK_GORON, GI_MM_MASK_GORON },
    { CFG_SHARED_MASK_ZORA, GI_OOT_MASK_ZORA, GI_MM_MASK_ZORA },
    { CFG_SHARED_SONG_EPONA, GI_OOT_SONG_EPONA, GI_MM_SONG_EPONA },
    { CFG_SHARED_SONG_EPONA, GI_OOT_SONG_NOTE_EPONA, GI_MM_SONG_NOTE_EPONA },
    { CFG_SHARED_SONG_TIME, GI_OOT_SONG_TIME, GI_MM_SONG_TIME },
    { CFG_SHARED_SONG_TIME, GI_OOT_SONG_NOTE_TIME, GI_MM_SONG_NOTE_TIME },
    { CFG_SHARED_SONG_STORMS, GI_OOT_SONG_STORMS, GI_MM_SONG_STORMS },
    { CFG_SHARED_SONG_STORMS, GI_OOT_SONG_NOTE_STORMS, GI_MM_SONG_NOTE_STORMS },
    { CFG_SHARED_SONG_EMPTINESS, GI_OOT_SONG_EMPTINESS, GI_MM_SONG_EMPTINESS },
    { CFG_SHARED_SONG_EMPTINESS, GI_OOT_SONG_NOTE_EMPTINESS, GI_MM_SONG_NOTE_EMPTINESS },
    { CFG_SHARED_SONG_HEALING, GI_OOT_SONG_HEALING, GI_MM_SONG_HEALING },
    { CFG_SHARED_SONG_HEALING, GI_OOT_SONG_NOTE_HEALING, GI_MM_SONG_NOTE_HEALING },
    { CFG_SHARED_SONG_SOARING, GI_OOT_SONG_SOARING, GI_MM_SONG_SOARING },
    { CFG_SHARED_SONG_SOARING, GI_OOT_SONG_NOTE_SOARING, GI_MM_SONG_NOTE_SOARING },
    { CFG_SHARED_SONG_AWAKENING, GI_OOT_SONG_AWAKENING, GI_MM_SONG_AWAKENING },
    { CFG_SHARED_SONG_AWAKENING, GI_OOT_SONG_NOTE_AWAKENING, GI_MM_SONG_NOTE_AWAKENING },
    { CFG_SHARED_SONG_GORON, GI_OOT_SONG_GORON, GI_MM_SONG_GORON },
    { CFG_SHARED_SONG_GORON, GI_OOT_SONG_GORON_HALF, GI_MM_SONG_GORON_HALF },
    { CFG_SHARED_SONG_GORON, GI_OOT_SONG_NOTE_GORON, GI_MM_SONG_NOTE_GORON },
    { CFG_SHARED_SONG_ZORA, GI_OOT_SONG_ZORA, GI_MM_SONG_ZORA },
    { CFG_SHARED_SONG_ZORA, GI_OOT_SONG_NOTE_ZORA, GI_MM_SONG_NOTE_ZORA },
    { CFG_SHARED_SONG_ORDER, GI_OOT_SONG_ORDER, GI_MM_SONG_ORDER },
    { CFG_SHARED_SONG_ORDER, GI_OOT_SONG_NOTE_ORDER, GI_MM_SONG_NOTE_ORDER },
    { CFG_SHARED_SONG_ZELDA, GI_OOT_SONG_ZELDA, GI_MM_SONG_ZELDA },
    { CFG_SHARED_SONG_ZELDA, GI_OOT_SONG_NOTE_ZELDA, GI_MM_SONG_NOTE_ZELDA },
    { CFG_SHARED_SONG_SARIA, GI_OOT_SONG_SARIA, GI_MM_SONG_SARIA },
    { CFG_SHARED_SONG_SARIA, GI_OOT_SONG_NOTE_SARIA, GI_MM_SONG_NOTE_SARIA },
    { CFG_SHARED_SONG_SUN, GI_OOT_SONG_SUN, GI_MM_SONG_SUN },
    { CFG_SHARED_SONG_SUN, GI_OOT_SONG_NOTE_SUN, GI_MM_SONG_NOTE_SUN },
    { CFG_SHARED_SONG_TP_FIRE, GI_OOT_SONG_TP_FIRE, GI_MM_SONG_TP_FIRE },
    { CFG_SHARED_SONG_TP_FIRE, GI_OOT_SONG_NOTE_TP_FIRE, GI_MM_SONG_NOTE_TP_FIRE },
    { CFG_SHARED_SONG_TP_FOREST, GI_OOT_SONG_TP_FOREST, GI_MM_SONG_TP_FOREST },
    { CFG_SHARED_SONG_TP_FOREST, GI_OOT_SONG_NOTE_TP_FOREST, GI_MM_SONG_NOTE_TP_FOREST },
    { CFG_SHARED_SONG_TP_LIGHT, GI_OOT_SONG_TP_LIGHT, GI_MM_SONG_TP_LIGHT },
    { CFG_SHARED_SONG_TP_LIGHT, GI_OOT_SONG_NOTE_TP_LIGHT, GI_MM_SONG_NOTE_TP_LIGHT },
    { CFG_SHARED_SONG_TP_SHADOW, GI_OOT_SONG_TP_SHADOW, GI_MM_SONG_TP_SHADOW },
    { CFG_SHARED_SONG_TP_SHADOW, GI_OOT_SONG_NOTE_TP_SHADOW, GI_MM_SONG_NOTE_TP_SHADOW },
    { CFG_SHARED_SONG_TP_SPIRIT, GI_OOT_SONG_TP_SPIRIT, GI_MM_SONG_TP_SPIRIT },
    { CFG_SHARED_SONG_TP_SPIRIT, GI_OOT_SONG_NOTE_TP_SPIRIT, GI_MM_SONG_NOTE_TP_SPIRIT },
    { CFG_SHARED_SONG_TP_WATER, GI_OOT_SONG_TP_WATER, GI_MM_SONG_TP_WATER },
    { CFG_SHARED_SONG_TP_WATER, GI_OOT_SONG_NOTE_TP_WATER, GI_MM_SONG_NOTE_TP_WATER },
    { CFG_SHARED_SKELETON_KEY, GI_OOT_SKELETON_KEY, GI_MM_SKELETON_KEY },
    { CFG_SHARED_PLATINUM_TOKEN, GI_OOT_PLATINUM_TOKEN, GI_MM_PLATINUM_TOKEN },
    { CFG_SHARED_MAGIC, GI_OOT_MAGIC_UPGRADE, GI_MM_MAGIC_UPGRADE },
    { CFG_SHARED_MAGIC, GI_OOT_MAGIC_UPGRADE2, GI_MM_MAGIC_UPGRADE2 },
    { CFG_SHARED_OCARINA_BUTTONS, GI_OOT_BUTTON_A, GI_MM_BUTTON_A },
    { CFG_SHARED_OCARINA_BUTTONS, GI_OOT_BUTTON_C_RIGHT, GI_MM_BUTTON_C_RIGHT },
    { CFG_SHARED_OCARINA_BUTTONS, GI_OOT_BUTTON_C_LEFT, GI_MM_BUTTON_C_LEFT },
    { CFG_SHARED_OCARINA_BUTTONS, GI_OOT_BUTTON_C_UP, GI_MM_BUTTON_C_UP },
    { CFG_SHARED_OCARINA_BUTTONS, GI_OOT_BUTTON_C_DOWN, GI_MM_BUTTON_C_DOWN },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_OCTOROK, GI_MM_SOUL_ENEMY_OCTOROK },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_WALLMASTER, GI_MM_SOUL_ENEMY_WALLMASTER },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_DODONGO, GI_MM_SOUL_ENEMY_DODONGO },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_KEESE, GI_MM_SOUL_ENEMY_KEESE },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_TEKTITE, GI_MM_SOUL_ENEMY_TEKTITE },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_PEAHAT, GI_MM_SOUL_ENEMY_PEAHAT },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_LIZALFOS_DINOLFOS, GI_MM_SOUL_ENEMY_LIZALFOS_DINOLFOS },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_SKULLTULA, GI_MM_SOUL_ENEMY_SKULLTULA },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_ARMOS, GI_MM_SOUL_ENEMY_ARMOS },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_DEKU_BABA, GI_MM_SOUL_ENEMY_DEKU_BABA },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_DEKU_SCRUB, GI_MM_SOUL_ENEMY_DEKU_SCRUB },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_BUBBLE, GI_MM_SOUL_ENEMY_BUBBLE },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_BEAMOS, GI_MM_SOUL_ENEMY_BEAMOS },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_REDEAD_GIBDO, GI_MM_SOUL_ENEMY_REDEAD_GIBDO },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_SKULLWALLTULA, GI_MM_SOUL_ENEMY_SKULLWALLTULA },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_SHELL_BLADE, GI_MM_SOUL_ENEMY_SHELL_BLADE },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_LIKE_LIKE, GI_MM_SOUL_ENEMY_LIKE_LIKE },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_IRON_KNUCKLE, GI_MM_SOUL_ENEMY_IRON_KNUCKLE },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_FREEZARD, GI_MM_SOUL_ENEMY_FREEZARD },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_WOLFOS, GI_MM_SOUL_ENEMY_WOLFOS },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_GUAY, GI_MM_SOUL_ENEMY_GUAY },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_FLYING_POT, GI_MM_SOUL_ENEMY_FLYING_POT },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_FLOORMASTER, GI_MM_SOUL_ENEMY_FLOORMASTER },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_LEEVER, GI_MM_SOUL_ENEMY_LEEVER },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_STALCHILD, GI_MM_SOUL_ENEMY_STALCHILD },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_POE, GI_MM_SOUL_ENEMY_POE },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_SHOOTING_GALLERY_OWNER, GI_MM_SOUL_NPC_SHOOTING_GALLERY_OWNER },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_BAZAAR_SHOPKEEPER, GI_MM_SOUL_NPC_BAZAAR_SHOPKEEPER },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_GORON, GI_MM_SOUL_NPC_GORON },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_GORON_CHILD, GI_MM_SOUL_NPC_GORON_CHILD },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_BOMBCHU_SHOPKEEPER, GI_MM_SOUL_NPC_BOMBCHU_SHOPKEEPER },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_BOMBERS, GI_MM_SOUL_NPC_BOMBERS },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_CITIZEN, GI_MM_SOUL_NPC_CITIZEN },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_COMPOSER_BROS, GI_MM_SOUL_NPC_COMPOSER_BROS },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_DAMPE, GI_MM_SOUL_NPC_DAMPE },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_CHEST_GAME_OWNER, GI_MM_SOUL_NPC_CHEST_GAME_OWNER },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_GORON_SHOPKEEPER, GI_MM_SOUL_NPC_GORON_SHOPKEEPER },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_HONEY_DARLING, GI_MM_SOUL_NPC_HONEY_DARLING },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_RUTO, GI_MM_SOUL_NPC_RUTO },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_MEDIGORON, GI_MM_SOUL_NPC_MEDIGORON },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_BIGGORON, GI_MM_SOUL_NPC_BIGGORON },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_TALON, GI_MM_SOUL_NPC_TALON },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_ASTRONOMER, GI_MM_SOUL_NPC_ASTRONOMER },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_POE_COLLECTOR, GI_MM_SOUL_NPC_POE_COLLECTOR },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_BOMBCHU_BOWLING_LADY, GI_MM_SOUL_NPC_BOMBCHU_BOWLING_LADY },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_FISHING_POND_OWNER, GI_MM_SOUL_NPC_FISHING_POND_OWNER },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_ROOFTOP_MAN, GI_MM_SOUL_NPC_ROOFTOP_MAN },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_ZORA, GI_MM_SOUL_NPC_ZORA },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_ZORA_SHOPKEEPER, GI_MM_SOUL_NPC_ZORA_SHOPKEEPER },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_MALON, GI_MM_SOUL_NPC_MALON },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_BEAN_SALESMAN, GI_MM_SOUL_NPC_BEAN_SALESMAN },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_CARPENTERS, GI_MM_SOUL_NPC_CARPENTERS },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_ANJU, GI_MM_SOUL_NPC_ANJU },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_GURU_GURU, GI_MM_SOUL_NPC_GURU_GURU },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_SCIENTIST, GI_MM_SOUL_NPC_SCIENTIST },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_GORMAN, GI_MM_SOUL_NPC_GORMAN },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_GROG, GI_MM_SOUL_NPC_GROG },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_DOG_LADY, GI_MM_SOUL_NPC_DOG_LADY },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_CARPET_MAN, GI_MM_SOUL_NPC_CARPET_MAN },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_OLD_HAG, GI_MM_SOUL_NPC_OLD_HAG },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_BANKER, GI_MM_SOUL_NPC_BANKER },
    { CFG_SHARED_SOULS_ANIMAL, GI_OOT_SOUL_ANIMAL_CUCCO, GI_MM_SOUL_ANIMAL_CUCCO },
    { CFG_SHARED_SOULS_ANIMAL, GI_OOT_SOUL_ANIMAL_COW, GI_MM_SOUL_ANIMAL_COW },
    { CFG_SHARED_SOULS_ANIMAL, GI_OOT_SOUL_ANIMAL_DOG, GI_MM_SOUL_ANIMAL_DOG },
    { CFG_SHARED_SOULS_ANIMAL, GI_OOT_SOUL_ANIMAL_BUTTERFLY, GI_MM_SOUL_ANIMAL_BUTTERFLY },
    { CFG_SHARED_SOULS_MISC,  GI_OOT_SOUL_MISC_GS, GI_MM_SOUL_MISC_GS },
    { CFG_SHARED_SOULS_MISC,  GI_OOT_SOUL_MISC_BUSINESS_SCRUB, GI_MM_SOUL_MISC_BUSINESS_SCRUB },
    { CFG_SHARED_SPELL_FIRE, GI_OOT_SPELL_FIRE, GI_MM_SPELL_FIRE },
    { CFG_SHARED_SPELL_WIND, GI_OOT_SPELL_WIND, GI_MM_SPELL_WIND },
    { CFG_SHARED_SPELL_LOVE, GI_OOT_SPELL_LOVE, GI_MM_SPELL_LOVE },
    { CFG_SHARED_BOOTS_IRON, GI_OOT_BOOTS_IRON, GI_MM_BOOTS_IRON },
    { CFG_SHARED_BOOTS_HOVER, GI_OOT_BOOTS_HOVER, GI_MM_BOOTS_HOVER },
    { CFG_SHARED_TUNIC_GORON, GI_OOT_TUNIC_GORON, GI_MM_TUNIC_GORON },
    { CFG_SHARED_TUNIC_ZORA, GI_OOT_TUNIC_ZORA, GI_MM_TUNIC_ZORA },
    { CFG_SHARED_MASK_BLAST, GI_OOT_MASK_BLAST, GI_MM_MASK_BLAST },
    { CFG_SHARED_MASK_STONE, GI_OOT_MASK_STONE, GI_MM_MASK_STONE },
    { CFG_SHARED_MASK_KAMARO, GI_OOT_MASK_KAMARO, GI_MM_MASK_KAMARO },
    { CFG_SHARED_MASK_GERUDO, GI_OOT_MASK_GERUDO, GI_MM_MASK_GERUDO },
    { CFG_SHARED_MASK_SKULL, GI_OOT_MASK_SKULL, GI_MM_MASK_SKULL },
    { CFG_SHARED_MASK_SPOOKY, GI_OOT_MASK_SPOOKY, GI_MM_MASK_SPOOKY },
    { CFG_SHARED_SCALES, GI_OOT_SCALE_BRONZE, GI_MM_SCALE_BRONZE },
    { CFG_SHARED_SCALES, GI_OOT_SCALE_SILVER, GI_MM_SCALE_SILVER },
    { CFG_SHARED_SCALES, GI_OOT_SCALE_GOLDEN, GI_MM_SCALE_GOLDEN },
    { CFG_SHARED_STRENGTH, GI_OOT_GORON_BRACELET, GI_MM_GORON_BRACELET },
    { CFG_SHARED_STRENGTH, GI_OOT_SILVER_GAUNTLETS, GI_MM_SILVER_GAUNTLETS },
    { CFG_SHARED_STRENGTH, GI_OOT_GOLDEN_GAUNTLETS, GI_MM_GOLDEN_GAUNTLETS },
    { CFG_SHARED_CHILD_SWORDS, GI_OOT_SWORD_KOKIRI, GI_MM_SWORD_KOKIRI },
    { CFG_SHARED_CHILD_SWORDS, GI_OOT_SWORD_RAZOR, GI_MM_SWORD_RAZOR },
    { CFG_SHARED_CHILD_SWORDS, GI_OOT_SWORD_GILDED, GI_MM_SWORD_GILDED },
    { CFG_SHARED_MASTER_SWORD, GI_OOT_SWORD_MASTER, GI_MM_SWORD_MASTER },
    { CFG_SHARED_GORON_SWORDS, GI_OOT_SWORD_KNIFE, GI_MM_SWORD_KNIFE },
    { CFG_SHARED_GORON_SWORDS, GI_OOT_SWORD_BIGGORON,GI_MM_SWORD_BIGGORON },
    { CFG_SHARED_SOULS_NPC, GI_OOT_SOUL_NPC_THIEVES, GI_MM_SOUL_NPC_THIEVES },
    { CFG_SHARED_SOULS_ENEMY, GI_OOT_SOUL_ENEMY_THIEVES, GI_MM_SOUL_ENEMY_THIEVES },
    { CFG_SHARED_HAMMER, GI_OOT_HAMMER, GI_MM_HAMMER },
    { CFG_SHARED_BOOMERANG, GI_OOT_BOOMERANG, GI_MM_BOOMERANG },
    { CFG_SHARED_BOWS, GI_OOT_BOW, GI_MM_BOW },
    { CFG_SHARED_BOWS, GI_OOT_QUIVER2, GI_MM_QUIVER2 },
    { CFG_SHARED_BOWS, GI_OOT_QUIVER3, GI_MM_QUIVER3 },
    { CFG_SHARED_SLINGSHOT, GI_OOT_SLINGSHOT, GI_MM_SLINGSHOT },
    { CFG_SHARED_SLINGSHOT, GI_OOT_BULLET_BAG2, GI_MM_BULLET_BAG2 },
    { CFG_SHARED_SLINGSHOT, GI_OOT_BULLET_BAG3, GI_MM_BULLET_BAG3 },
    { CFG_SHARED_GREAT_FAIRY_SWORD, GI_OOT_GREAT_FAIRY_SWORD, GI_MM_GREAT_FAIRY_SWORD },
    { CFG_SHARED_NUTS_STICKS, GI_OOT_STICK_UPGRADE, GI_MM_STICK_UPGRADE },
    { CFG_SHARED_NUTS_STICKS, GI_OOT_STICK_UPGRADE2, GI_MM_STICK_UPGRADE2 },
    { CFG_SHARED_NUTS_STICKS, GI_OOT_STICK_UPGRADE3, GI_MM_STICK_UPGRADE3 },
    { CFG_SHARED_NUTS_STICKS, GI_OOT_NUT_UPGRADE,  GI_MM_NUT_UPGRADE },
    { CFG_SHARED_NUTS_STICKS, GI_OOT_NUT_UPGRADE2, GI_MM_NUT_UPGRADE2 },
    { CFG_SHARED_NUTS_STICKS, GI_OOT_NUT_UPGRADE3, GI_MM_NUT_UPGRADE3 },
    { CFG_SHARED_STONE_OF_AGONY, GI_OOT_STONE_OF_AGONY, GI_MM_STONE_OF_AGONY },
    { CFG_SHARED_SPIN_UPGRADE, GI_OOT_SPIN_UPGRADE, GI_MM_SPIN_UPGRADE },
    { CFG_SHARED_POWDER_KEG, GI_OOT_POWDER_KEG, GI_MM_POWDER_KEG },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_EMPTY, GI_MM_BOTTLE_EMPTY },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_MILK, GI_MM_BOTTLE_MILK },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_RUTO_LETTER, GI_MM_BOTTLE_RUTO_LETTER },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_POTION_RED, GI_MM_BOTTLE_POTION_RED },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_POTION_GREEN, GI_MM_BOTTLE_POTION_GREEN },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_POTION_BLUE, GI_MM_BOTTLE_POTION_BLUE },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_FAIRY, GI_MM_BOTTLE_FAIRY },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_POE, GI_MM_BOTTLE_POE },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_BIG_POE, GI_MM_BOTTLE_BIG_POE },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_BLUE_FIRE, GI_MM_BOTTLE_BLUE_FIRE },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLED_GOLD_DUST, GI_MM_BOTTLED_GOLD_DUST },
    { CFG_SHARED_BOTTLES, GI_OOT_BOTTLE_CHATEAU, GI_MM_BOTTLE_CHATEAU },
    { CFG_SHARED_BOTTLES, GI_OOT_POTION_RED, GI_MM_POTION_RED },
    { CFG_SHARED_BOTTLES, GI_OOT_POTION_GREEN, GI_MM_POTION_GREEN },
    { CFG_SHARED_BOTTLES, GI_OOT_POTION_BLUE, GI_MM_POTION_BLUE },
    { CFG_SHARED_BOTTLES, GI_OOT_FAIRY, GI_MM_FAIRY },
    { CFG_SHARED_BOTTLES, GI_OOT_MILK, GI_MM_MILK },
    { CFG_SHARED_BOTTLES, GI_OOT_FISH, GI_MM_FISH },
    { CFG_SHARED_BOTTLES, GI_OOT_BUGS, GI_MM_BUGS },
    { CFG_SHARED_BOTTLES, GI_OOT_BLUE_FIRE, GI_MM_BLUE_FIRE },
    { CFG_SHARED_BOTTLES, GI_OOT_POE, GI_MM_POE },
    { CFG_SHARED_BOTTLES, GI_OOT_BIG_POE, GI_MM_BIG_POE },
    { CFG_SHARED_BOTTLES, GI_OOT_WEIRD_MUSHROOM, GI_MM_WEIRD_MUSHROOM } ,
    { CFG_SHARED_BOTTLES, GI_OOT_CHATEAU, GI_MM_CHATEAU } ,
    { CFG_SHARED_BOTTLES, GI_OOT_GOLD_DUST, GI_MM_GOLD_DUST } ,
    { CFG_SHARED_BOTTLES, GI_OOT_SEAHORSE2, GI_MM_SEAHORSE2 } ,
    { CFG_SHARED_SHOVEL, GI_OOT_SHOVEL, GI_MM_SHOVEL },
};

int Item_Add(PlayState* play, s16 gi)
{
    const SharedItem* si;
    int count;
    s16 otherGi;

    count = Item_AddImpl(play, gi);
    for (int i = 0; i < ARRAY_COUNT(kSimpleSharedItems); ++i)
    {
        si = &kSimpleSharedItems[i];
        if (si->gi == gi)
            otherGi = si->gi2;
        else if (si->gi2 == gi)
            otherGi = si->gi;
        else
            continue;
        if (Config_Flag(si->cfg))
            Item_AddImpl(play, otherGi);
        break;
    }
    return count;
}
