#include "z_en_box.h"
#include "overlays/actors/ovl_Demo_Kankyo/z_demo_kankyo.h"

#include "libc64/qrand.h"
#include "gfx.h"
#include "gfx_setupdl.h"
#include "ichain.h"
#include "one_point_cutscene.h"
#include "sequence.h"
#include "sfx.h"
#include "sys_math3d.h"
#include "sys_matrix.h"
#include "z_lib.h"
#include "z64audio.h"
#include "z64curve.h"
#include "z64effect.h"
#include "z64ocarina.h"
#include "z64play.h"
#include "z64player.h"
#include "z64save.h"
#include <combo/item.h>
#include <combo/actor.h>

#include "assets/objects/object_box/object_box.h"

#define FLAGS 0

// movement flags

/*
set on init unless treasure flag is set
if clear, chest moves (Actor_MoveXZGravity) (falls, likely)
ends up cleared from SWITCH_FLAG_FALL types when switch flag is set
*/
#define ENBOX_MOVE_IMMOBILE (1 << 0)
/*
set in the logic for SWITCH_FLAG_FALL types
otherwise unused
*/
#define ENBOX_MOVE_UNUSED (1 << 1)
/*
set with 50% chance on init for SWITCH_FLAG_FALL types
only used for SWITCH_FLAG_FALL types
ends up "blinking" (set/clear every frame) once switch flag is set,
if some collision-related condition (?) is met
only used for signum of z rotation
*/
#define ENBOX_MOVE_FALL_ANGLE_SIDE (1 << 2)
/*
when set, gets cleared next EnBox_Update call and clip to the floor
*/
#define ENBOX_MOVE_STICK_TO_GROUND (1 << 4)

typedef enum EnBoxStateUnk1FB {
    ENBOX_STATE_0, // waiting for player near / player available / player ? (IDLE)
    ENBOX_STATE_1, // used only temporarily, maybe "player is ready" ?
    ENBOX_STATE_2  // waiting for something message context-related
} EnBoxStateUnk1FB;

void EnBox_Init(Actor* thisx, PlayState* play2);
void EnBox_Destroy(Actor* thisx, PlayState* play);
void EnBox_Update(Actor* thisx, PlayState* play);
void EnBox_Draw(Actor* thisx, PlayState* play);

void EnBox_FallOnSwitchFlag(EnBox* this, PlayState* play);
void func_809C9700(EnBox* this, PlayState* play);
void EnBox_AppearOnSwitchFlag(EnBox* this, PlayState* play);
void EnBox_AppearOnRoomClear(EnBox* this, PlayState* play);
void EnBox_AppearInit(EnBox* this, PlayState* play);
void EnBox_AppearAnimation(EnBox* this, PlayState* play);
void EnBox_WaitOpen(EnBox* this, PlayState* play);
void EnBox_Open(EnBox* this, PlayState* play);

ActorProfile En_Box_Profile = {
    /**/ ACTOR_EN_BOX,
    /**/ ACTORCAT_CHEST,
    /**/ FLAGS,
    /**/ OBJECT_BOX,
    /**/ sizeof(EnBox),
    /**/ EnBox_Init,
    /**/ EnBox_Destroy,
    /**/ EnBox_Update,
    /**/ EnBox_Draw,
};

static AnimationHeader* sAnimations[4] = { &gTreasureChestAnim_00024C, &gTreasureChestAnim_000128,
                                           &gTreasureChestAnim_00043C, &gTreasureChestAnim_00043C };

static const u16 sChestItems[0x80] = {
    /* 0x00 */ GI_NONE,
    /* 0x01 */ GI_OOT_BOMBS_5, // GI_BOMBS_5
    /* 0x02 */ GI_OOT_NUTS_5, // GI_DEKU_NUTS_5
    /* 0x03 */ GI_OOT_BOMBCHU_10, // GI_BOMBCHUS_10
    /* 0x04 */ GI_OOT_BOW, // GI_BOW
    /* 0x05 */ GI_OOT_SLINGSHOT, // GI_SLINGSHOT
    /* 0x06 */ GI_OOT_BOOMERANG, // GI_BOOMERANG
    /* 0x07 */ GI_OOT_STICK, // GI_DEKU_STICKS_1
    /* 0x08 */ GI_OOT_HOOKSHOT, // GI_HOOKSHOT
    /* 0x09 */ GI_OOT_LONGSHOT, // GI_LONGSHOT
    /* 0x0A */ GI_OOT_LENS, // GI_LENS_OF_TRUTH
    /* 0x0B */ GI_OOT_ZELDA_LETTER, // GI_ZELDAS_LETTER
    /* 0x0C */ GI_OOT_OCARINA_TIME, // GI_OCARINA_OF_TIME
    /* 0x0D */ GI_OOT_HAMMER, // GI_HAMMER
    /* 0x0E */ GI_OOT_COJIRO, // GI_COJIRO
    /* 0x0F */ GI_OOT_BOTTLE_EMPTY, // GI_BOTTLE_EMPTY
    /* 0x10 */ GI_OOT_POTION_RED, // GI_BOTTLE_POTION_RED
    /* 0x11 */ GI_OOT_POTION_GREEN, // GI_BOTTLE_POTION_GREEN
    /* 0x12 */ GI_OOT_POTION_BLUE, // GI_BOTTLE_POTION_BLUE
    /* 0x13 */ GI_OOT_FAIRY, // GI_BOTTLE_FAIRY
    /* 0x14 */ GI_OOT_BOTTLE_MILK, // GI_BOTTLE_MILK_FULL
    /* 0x15 */ GI_OOT_BOTTLE_RUTO_LETTER, // GI_BOTTLE_RUTOS_LETTER
    /* 0x16 */ GI_OOT_MAGIC_BEAN, // GI_MAGIC_BEAN
    /* 0x17 */ GI_OOT_MASK_SKULL, // GI_MASK_SKULL
    /* 0x18 */ GI_OOT_MASK_SPOOKY, // GI_MASK_SPOOKY
    /* 0x19 */ GI_OOT_CHICKEN, // GI_CHICKEN
    /* 0x1A */ GI_OOT_MASK_KEATON, // GI_MASK_KEATON
    /* 0x1B */ GI_OOT_MASK_BUNNY, // GI_MASK_BUNNY_HOOD
    /* 0x1C */ GI_OOT_MASK_TRUTH, // GI_MASK_TRUTH
    /* 0x1D */ GI_OOT_POCKET_EGG, // GI_POCKET_EGG
    /* 0x1E */ GI_OOT_POCKET_CUCCO, // GI_POCKET_CUCCO
    /* 0x1F */ GI_OOT_ODD_MUSHROOM, // GI_ODD_MUSHROOM
    /* 0x20 */ GI_OOT_ODD_POTION, // GI_ODD_POTION
    /* 0x21 */ GI_OOT_POACHER_SAW, // GI_POACHERS_SAW
    /* 0x22 */ GI_OOT_BROKEN_GORON_SWORD, // GI_BROKEN_GORONS_SWORD
    /* 0x23 */ GI_OOT_PRESCRIPTION, // GI_PRESCRIPTION
    /* 0x24 */ GI_OOT_EYEBALL_FROG, // GI_EYEBALL_FROG
    /* 0x25 */ GI_OOT_EYE_DROPS, // GI_EYE_DROPS
    /* 0x26 */ GI_OOT_CLAIM_CHECK, // GI_CLAIM_CHECK
    /* 0x27 */ GI_OOT_SWORD_KOKIRI, // GI_SWORD_KOKIRI
    /* 0x28 */ GI_OOT_SWORD_KNIFE, // GI_SWORD_KNIFE
    /* 0x29 */ GI_OOT_SHIELD_DEKU, // GI_SHIELD_DEKU
    /* 0x2A */ GI_OOT_SHIELD_HYLIAN, // GI_SHIELD_HYLIAN
    /* 0x2B */ GI_OOT_SHIELD_MIRROR, // GI_SHIELD_MIRROR
    /* 0x2C */ GI_OOT_TUNIC_GORON, // GI_TUNIC_GORON
    /* 0x2D */ GI_OOT_TUNIC_ZORA, // GI_TUNIC_ZORA
    /* 0x2E */ GI_OOT_BOOTS_IRON, // GI_BOOTS_IRON
    /* 0x2F */ GI_OOT_BOOTS_HOVER, // GI_BOOTS_HOVER
    /* 0x30 */ GI_NONE, // GI_QUIVER_40
    /* 0x31 */ GI_NONE, // GI_QUIVER_50
    /* 0x32 */ GI_OOT_BOMB_BAG, // GI_BOMB_BAG_20
    /* 0x33 */ GI_NONE, // GI_BOMB_BAG_30
    /* 0x34 */ GI_NONE, // GI_BOMB_BAG_40
    /* 0x35 */ GI_OOT_SILVER_GAUNTLETS, // GI_SILVER_GAUNTLETS
    /* 0x36 */ GI_OOT_GOLDEN_GAUNTLETS, // GI_GOLD_GAUNTLETS
    /* 0x37 */ GI_OOT_SCALE_SILVER, // GI_SCALE_SILVER
    /* 0x38 */ GI_OOT_SCALE_GOLDEN, // GI_SCALE_GOLDEN
    /* 0x39 */ GI_OOT_STONE_OF_AGONY, // GI_STONE_OF_AGONY
    /* 0x3A */ GI_OOT_GERUDO_CARD, // GI_GERUDOS_CARD
    /* 0x3B */ GI_NONE, // GI_OCARINA_FAIRY
    /* 0x3C */ GI_OOT_DEKU_SEEDS_5, // GI_DEKU_SEEDS_5
    /* 0x3D */ GI_OOT_HEART_CONTAINER, // GI_HEART_CONTAINER
    /* 0x3E */ GI_OOT_HEART_PIECE, // GI_HEART_PIECE
    /* 0x3F */ GI_OOT_BOSS_KEY, // GI_BOSS_KEY
    /* 0x40 */ GI_OOT_COMPASS, // GI_COMPASS
    /* 0x41 */ GI_OOT_MAP, // GI_DUNGEON_MAP
    /* 0x42 */ GI_OOT_SMALL_KEY, // GI_SMALL_KEY
    /* 0x43 */ GI_OOT_MAGIC_JAR_SMALL, // GI_MAGIC_JAR_SMALL
    /* 0x44 */ GI_OOT_MAGIC_JAR_LARGE, // GI_MAGIC_JAR_LARGE
    /* 0x45 */ GI_OOT_WALLET2, // GI_WALLET_ADULT
    /* 0x46 */ GI_NONE, // GI_WALLET_GIANT
    /* 0x47 */ GI_OOT_WEIRD_EGG, // GI_WEIRD_EGG
    /* 0x48 */ GI_OOT_RECOVERY_HEART, // GI_RECOVERY_HEART
    /* 0x49 */ GI_OOT_ARROWS_5, // GI_ARROWS_5
    /* 0x4A */ GI_OOT_ARROWS_10, // GI_ARROWS_10
    /* 0x4B */ GI_OOT_ARROWS_30, // GI_ARROWS_30
    /* 0x4C */ GI_OOT_RUPEE_GREEN, // GI_RUPEE_GREEN
    /* 0x4D */ GI_OOT_RUPEE_BLUE, // GI_RUPEE_BLUE
    /* 0x4E */ GI_OOT_RUPEE_RED, // GI_RUPEE_RED
    /* 0x4F */ GI_OOT_HEART_CONTAINER2, // GI_HEART_CONTAINER_2
    /* 0x50 */ GI_OOT_MILK, // GI_MILK
    /* 0x51 */ GI_OOT_MASK_GORON, // GI_MASK_GORON
    /* 0x52 */ GI_OOT_MASK_ZORA, // GI_MASK_ZORA
    /* 0x53 */ GI_OOT_MASK_GERUDO, // GI_MASK_GERUDO
    /* 0x54 */ GI_OOT_GORON_BRACELET, // GI_GORONS_BRACELET
    /* 0x55 */ GI_OOT_RUPEE_PURPLE, // GI_RUPEE_PURPLE
    /* 0x56 */ GI_OOT_RUPEE_HUGE, // GI_RUPEE_GOLD
    /* 0x57 */ GI_OOT_SWORD_BIGGORON, // GI_SWORD_BIGGORON
    /* 0x58 */ GI_OOT_ARROW_FIRE, // GI_ARROW_FIRE
    /* 0x59 */ GI_OOT_ARROW_ICE, // GI_ARROW_ICE
    /* 0x5A */ GI_NONE, // GI_ARROW_LIGHT
    /* 0x5B */ GI_NONE, // GI_SKULL_TOKEN
    /* 0x5C */ GI_OOT_SPELL_FIRE, // GI_DINS_FIRE
    /* 0x5D */ GI_OOT_SPELL_WIND, // GI_FARORES_WIND
    /* 0x5E */ GI_OOT_SPELL_LOVE, // GI_NAYRUS_LOVE
    /* 0x5F */ GI_NONE, // GI_BULLET_BAG_30
    /* 0x60 */ GI_NONE, // GI_BULLET_BAG_40
    /* 0x61 */ GI_NONE, // GI_DEKU_STICKS_5
    /* 0x62 */ GI_NONE, // GI_DEKU_STICKS_10
    /* 0x63 */ GI_NONE, // GI_DEKU_NUTS_5_2
    /* 0x64 */ GI_OOT_NUTS_10, // GI_DEKU_NUTS_10
    /* 0x65 */ GI_OOT_BOMB, // GI_BOMBS_1
    /* 0x66 */ GI_OOT_BOMBS_10, // GI_BOMBS_10
    /* 0x67 */ GI_OOT_BOMBS_20, // GI_BOMBS_20
    /* 0x68 */ GI_OOT_BOMBS_30, // GI_BOMBS_30
    /* 0x69 */ GI_OOT_DEKU_SEEDS_30, // GI_DEKU_SEEDS_30
    /* 0x6A */ GI_OOT_BOMBCHU_5, // GI_BOMBCHUS_5
    /* 0x6B */ GI_OOT_BOMBCHU_20, // GI_BOMBCHUS_20
    /* 0x6C */ GI_OOT_FISH, // GI_BOTTLE_FISH
    /* 0x6D */ GI_OOT_BUGS, // GI_BOTTLE_BUGS
    /* 0x6E */ GI_OOT_BLUE_FIRE, // GI_BOTTLE_BLUE_FIRE
    /* 0x6F */ GI_OOT_POE, // GI_BOTTLE_POE
    /* 0x70 */ GI_OOT_BIG_POE, // GI_BOTTLE_BIG_POE
    /* 0x71 */ GI_OOT_TC_SMALL_KEY, // GI_DOOR_KEY
    /* 0x72 */ GI_OOT_TC_RUPEE_GREEN, // GI_RUPEE_GREEN_LOSE
    /* 0x73 */ GI_OOT_TC_RUPEE_BLUE, // GI_RUPEE_BLUE_LOSE
    /* 0x74 */ GI_OOT_TC_RUPEE_RED, // GI_RUPEE_RED_LOSE
    /* 0x75 */ GI_OOT_TC_RUPEE_PURPLE, // GI_RUPEE_PURPLE_LOSE
    /* 0x76 */ GI_OOT_TC_HEART_PIECE, // GI_HEART_PIECE_WIN
    /* 0x77 */ GI_NONE, // GI_DEKU_STICK_UPGRADE_20
    /* 0x78 */ GI_NONE, // GI_DEKU_STICK_UPGRADE_30
    /* 0x79 */ GI_NONE, // GI_DEKU_NUT_UPGRADE_30
    /* 0x7A */ GI_NONE, // GI_DEKU_NUT_UPGRADE_40
    /* 0x7B */ GI_NONE, // GI_BULLET_BAG_50
    /* 0x7C */ GI_OOT_TRAP_ICE, // GI_ICE_TRAP
    /* 0x7D */ GI_NONE, // GI_TEXT_0
    /* 0x7E */ GI_NONE,
    /* 0x7F */ GI_NONE,
};

static InitChainEntry sInitChain[] = {
    ICHAIN_U8(attentionRangeType, ATTENTION_RANGE_0, ICHAIN_STOP),
};

static UNK_TYPE sUnused;

static void EnBox_ItemQuery(EnBox* this, PlayState* play, ItemQuery* out)
{
    ItemQuery q = ITEM_QUERY_INIT;

    q.gi = sChestItems[PARAMS_GET_U(this->dyna.actor.params, 5, 7)];

    if (play->sceneId != SCENE_TREASURE_BOX_SHOP || q.gi == GI_OOT_TC_HEART_PIECE) {
        q.ovType = OV_CHEST;
        q.sceneId = play->sceneId;
        q.id = PARAMS_GET_U(this->dyna.actor.params, 0, 5);
    }

    *out = q;
}

void EnBox_SetupAction(EnBox* this, EnBoxActionFunc actionFunc) {
    this->actionFunc = actionFunc;
}

void EnBox_ClipToGround(EnBox* this, PlayState* play) {
    f32 newY;
    CollisionPoly* poly;
    s32 bgId;
    Vec3f checkPos;

    checkPos = this->dyna.actor.world.pos;
    checkPos.y += 1.0f;
    newY = BgCheck_EntityRaycastDown4(&play->colCtx, &poly, &bgId, &this->dyna.actor, &checkPos);
    if (newY != BGCHECK_Y_MIN) {
        this->dyna.actor.world.pos.y = newY;
    }
}

void EnBox_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnBox* this = (EnBox*)thisx;
    AnimationHeader* anim;
    CollisionHeader* colHeader;
    f32 animFrameStart;
    f32 endFrame;

    animFrameStart = 0.0f;
    anim = sAnimations[((void)0, gOotSave.linkAge)];
    colHeader = NULL;
    endFrame = Animation_GetLastFrame(anim);
    Actor_ProcessInitChain(&this->dyna.actor, sInitChain);

    DynaPolyActor_Init(&this->dyna, 0);
    CollisionHeader_GetVirtual(&gTreasureChestCol, &colHeader);
    this->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &this->dyna.actor, colHeader);
    DynaPoly_DisableCeilingCollision(play, &play->colCtx.dyna, this->dyna.bgId);

    this->movementFlags = 0;
    this->type = PARAMS_GET_U(thisx->params, 12, 4);
    this->iceSmokeTimer = 0;
    this->unk_1FB = ENBOX_STATE_0;
    this->dyna.actor.gravity = -5.5f;
    this->switchFlag = this->dyna.actor.world.rot.z;
    this->dyna.actor.minVelocityY = -50.0f;

    if (play) {} // helps the compiler store play2 into s1

    if (Flags_GetTreasure(play, PARAMS_GET_U(this->dyna.actor.params, 0, 5))) {
        this->alpha = 255;
        this->iceSmokeTimer = 100;
        EnBox_SetupAction(this, EnBox_Open);
        this->movementFlags |= ENBOX_MOVE_STICK_TO_GROUND;
        animFrameStart = endFrame;
    } else if ((this->type == ENBOX_TYPE_SWITCH_FLAG_FALL_BIG || this->type == ENBOX_TYPE_SWITCH_FLAG_FALL_SMALL) &&
               !Flags_GetSwitch(play, this->switchFlag)) {
        DynaPoly_DisableCollision(play, &play->colCtx.dyna, this->dyna.bgId);
        if (Rand_ZeroOne() < 0.5f) {
            this->movementFlags |= ENBOX_MOVE_FALL_ANGLE_SIDE;
        }
        this->unk_1A8 = -12;
        EnBox_SetupAction(this, EnBox_FallOnSwitchFlag);
        this->alpha = 0;
        this->movementFlags |= ENBOX_MOVE_IMMOBILE;
        this->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    } else if ((this->type == ENBOX_TYPE_ROOM_CLEAR_BIG || this->type == ENBOX_TYPE_ROOM_CLEAR_SMALL) &&
               !Flags_GetClear(play, this->dyna.actor.room)) {
        EnBox_SetupAction(this, EnBox_AppearOnRoomClear);
        DynaPoly_DisableCollision(play, &play->colCtx.dyna, this->dyna.bgId);
        this->movementFlags |= ENBOX_MOVE_IMMOBILE;
        this->dyna.actor.world.pos.y = this->dyna.actor.home.pos.y - 50.0f;
        this->alpha = 0;
        this->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    } else if (this->type == ENBOX_TYPE_9 || this->type == ENBOX_TYPE_10) {
        EnBox_SetupAction(this, func_809C9700);
        this->dyna.actor.flags |= ACTOR_FLAG_UPDATE_DURING_OCARINA;
        DynaPoly_DisableCollision(play, &play->colCtx.dyna, this->dyna.bgId);
        this->movementFlags |= ENBOX_MOVE_IMMOBILE;
        this->dyna.actor.world.pos.y = this->dyna.actor.home.pos.y - 50.0f;
        this->alpha = 0;
        this->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    } else if (this->type == ENBOX_TYPE_SWITCH_FLAG_BIG && !Flags_GetSwitch(play, this->switchFlag)) {
        EnBox_SetupAction(this, EnBox_AppearOnSwitchFlag);
        DynaPoly_DisableCollision(play, &play->colCtx.dyna, this->dyna.bgId);
        this->movementFlags |= ENBOX_MOVE_IMMOBILE;
        this->dyna.actor.world.pos.y = this->dyna.actor.home.pos.y - 50.0f;
        this->alpha = 0;
        this->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    } else {
        if (this->type == ENBOX_TYPE_4 || this->type == ENBOX_TYPE_6) {
            this->dyna.actor.flags |= ACTOR_FLAG_REACT_TO_LENS;
        }
        EnBox_SetupAction(this, EnBox_WaitOpen);
        this->movementFlags |= ENBOX_MOVE_IMMOBILE;
        this->movementFlags |= ENBOX_MOVE_STICK_TO_GROUND;
    }

    this->dyna.actor.world.rot.y += 0x8000;
    this->dyna.actor.home.rot.z = this->dyna.actor.world.rot.z = this->dyna.actor.shape.rot.z = 0;

    //! @bug Flex skeleton is used as normal skeleton
    SkelAnime_Init(play, &this->skelanime, (SkeletonHeader*)&gTreasureChestSkel, anim, this->jointTable,
                   this->morphTable, 5);
    Animation_Change(&this->skelanime, anim, 1.5f, animFrameStart, endFrame, ANIMMODE_ONCE, 0.0f);

    switch (this->type) {
        case ENBOX_TYPE_SMALL:
        case ENBOX_TYPE_6:
        case ENBOX_TYPE_ROOM_CLEAR_SMALL:
        case ENBOX_TYPE_SWITCH_FLAG_FALL_SMALL:
            Actor_SetScale(&this->dyna.actor, 0.005f);
            Actor_SetFocus(&this->dyna.actor, 20.0f);
            break;
        default:
            Actor_SetScale(&this->dyna.actor, 0.01f);
            Actor_SetFocus(&this->dyna.actor, 40.0f);
    }
}

void EnBox_Destroy(Actor* thisx, PlayState* play) {
    EnBox* this = (EnBox*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, this->dyna.bgId);
}

void EnBox_RandomDustKinematic(EnBox* this, Vec3f* pos, Vec3f* velocity, Vec3f* accel) {
    f32 randomRadius = Rand_ZeroOne() * 25.0f;
    s16 randomAngle = Rand_ZeroOne() * 0x10000;

    *pos = this->dyna.actor.world.pos;
    pos->x += Math_SinS(randomAngle) * randomRadius;
    pos->z += Math_CosS(randomAngle) * randomRadius;

    velocity->y = 1.0f;
    velocity->x = Math_SinS(randomAngle);
    velocity->z = Math_CosS(randomAngle);

    accel->x = 0.0f;
    accel->y = 0.0f;
    accel->z = 0.0f;
}

/**
 * Spawns dust randomly around the chest when the chest hits the ground after falling (FALL types)
 */
void EnBox_SpawnDust(EnBox* this, PlayState* play) {
    s32 i;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;

    for (i = 0; i < 20; i++) {
        EnBox_RandomDustKinematic(this, &pos, &velocity, &accel);
        func_8002873C(play, &pos, &velocity, &accel, 100, 30, 15);
    }
}

/**
 * Used while the chest is falling (FALL types)
 */
void EnBox_Fall(EnBox* this, PlayState* play) {
    f32 yDiff;

    this->alpha = 255;
    this->movementFlags &= ~ENBOX_MOVE_IMMOBILE;
    if (this->dyna.actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        this->movementFlags |= ENBOX_MOVE_UNUSED;
        if (this->movementFlags & ENBOX_MOVE_FALL_ANGLE_SIDE) {
            this->movementFlags &= ~ENBOX_MOVE_FALL_ANGLE_SIDE;
        } else {
            this->movementFlags |= ENBOX_MOVE_FALL_ANGLE_SIDE;
        }
        if (this->type == ENBOX_TYPE_SWITCH_FLAG_FALL_BIG) {
            this->dyna.actor.velocity.y = -this->dyna.actor.velocity.y * 0.55f;
        } else {
            this->dyna.actor.velocity.y = -this->dyna.actor.velocity.y * 0.65f;
        }
        if (this->dyna.actor.velocity.y < 5.5f) {
            this->dyna.actor.shape.rot.z = 0;
            this->dyna.actor.world.pos.y = this->dyna.actor.floorHeight;
            EnBox_SetupAction(this, EnBox_WaitOpen);
            OnePointCutscene_EndCutscene(play, this->subCamId);
        }
        Audio_PlaySfxGeneral(NA_SE_EV_COFFIN_CAP_BOUND, &this->dyna.actor.projectedPos, 4, &gSfxDefaultFreqAndVolScale,
                             &gSfxDefaultFreqAndVolScale, &gSfxDefaultReverb);
        EnBox_SpawnDust(this, play);
    }
    yDiff = this->dyna.actor.world.pos.y - this->dyna.actor.floorHeight;
    if (this->movementFlags & ENBOX_MOVE_FALL_ANGLE_SIDE) {
        this->dyna.actor.shape.rot.z = yDiff * 50.0f;
    } else {
        this->dyna.actor.shape.rot.z = -yDiff * 50.0f;
    }
}

void EnBox_FallOnSwitchFlag(EnBox* this, PlayState* play) {
    s32 treasureFlag = PARAMS_GET_U(this->dyna.actor.params, 0, 5);

    if (treasureFlag >= ENBOX_TREASURE_FLAG_UNK_MIN && treasureFlag < ENBOX_TREASURE_FLAG_UNK_MAX) {
        Actor_SetClosestSecretDistance(&this->dyna.actor, play);
    }

    if (this->unk_1A8 >= 0) {
        EnBox_SetupAction(this, EnBox_Fall);
        this->subCamId = OnePointCutscene_Init(play, 4500, 9999, &this->dyna.actor, CAM_ID_MAIN);
        DynaPoly_EnableCollision(play, &play->colCtx.dyna, this->dyna.bgId);
    } else if (this->unk_1A8 >= -11) {
        this->unk_1A8++;
    } else if (Flags_GetSwitch(play, this->switchFlag)) {
        this->unk_1A8++;
    }
}

// used for types 9, 10
void func_809C9700(EnBox* this, PlayState* play) {
    s32 treasureFlag = PARAMS_GET_U(this->dyna.actor.params, 0, 5);
    Player* player = GET_PLAYER(play);

    if (treasureFlag >= ENBOX_TREASURE_FLAG_UNK_MIN && treasureFlag < ENBOX_TREASURE_FLAG_UNK_MAX) {
        Actor_SetClosestSecretDistance(&this->dyna.actor, play);
    }

    if (Math3D_Vec3fDistSq(&this->dyna.actor.world.pos, &player->actor.world.pos) > SQ(150.0f)) {
        this->unk_1FB = ENBOX_STATE_0;
    } else {
        if (this->unk_1FB == ENBOX_STATE_0) {
            if (!(player->stateFlags2 & PLAYER_STATE2_24)) {
                player->stateFlags2 |= PLAYER_STATE2_23;
                return;
            }
            this->unk_1FB = ENBOX_STATE_1;
        }

        if (this->unk_1FB == ENBOX_STATE_1) {
            Message_StartOcarina(play, OCARINA_ACTION_FREE_PLAY);
            this->unk_1FB = ENBOX_STATE_2;
        } else if (this->unk_1FB == ENBOX_STATE_2 && play->msgCtx.ocarinaMode == OCARINA_MODE_04) {
            if ((play->msgCtx.lastPlayedSong == OCARINA_SONG_LULLABY && this->type == ENBOX_TYPE_9) ||
                (play->msgCtx.lastPlayedSong == OCARINA_SONG_SUNS && this->type == ENBOX_TYPE_10)) {
                this->dyna.actor.flags &= ~ACTOR_FLAG_UPDATE_DURING_OCARINA;
                EnBox_SetupAction(this, EnBox_AppearInit);
                OnePointCutscene_Attention(play, &this->dyna.actor);
                this->unk_1A8 = 0;
                this->unk_1FB = ENBOX_STATE_0;
            } else {
                this->unk_1FB = ENBOX_STATE_0;
            }
        }
    }
}

void EnBox_AppearOnSwitchFlag(EnBox* this, PlayState* play) {
    s32 treasureFlag = PARAMS_GET_U(this->dyna.actor.params, 0, 5);

    if (treasureFlag >= ENBOX_TREASURE_FLAG_UNK_MIN && treasureFlag < ENBOX_TREASURE_FLAG_UNK_MAX) {
        Actor_SetClosestSecretDistance(&this->dyna.actor, play);
    }

    if (Flags_GetSwitch(play, this->switchFlag)) {
        OnePointCutscene_Attention(play, &this->dyna.actor);
        EnBox_SetupAction(this, EnBox_AppearInit);
        this->unk_1A8 = -30;
    }
}

void EnBox_AppearOnRoomClear(EnBox* this, PlayState* play) {
    s32 treasureFlag = PARAMS_GET_U(this->dyna.actor.params, 0, 5);

    if (treasureFlag >= ENBOX_TREASURE_FLAG_UNK_MIN && treasureFlag < ENBOX_TREASURE_FLAG_UNK_MAX) {
        Actor_SetClosestSecretDistance(&this->dyna.actor, play);
    }

    if (Flags_GetTempClear(play, this->dyna.actor.room) && !Player_InCsMode(play)) {
        Flags_SetClear(play, this->dyna.actor.room);
        EnBox_SetupAction(this, EnBox_AppearInit);
        OnePointCutscene_Attention(play, &this->dyna.actor);
        if (OnePointCutscene_CheckForCategory(play, this->dyna.actor.category)) {
            this->unk_1A8 = 0;
        } else {
            this->unk_1A8 = -30;
        }
    }
}

/**
 * The chest is ready to appear, possibly waiting for camera/cutscene-related stuff to happen
 */
void EnBox_AppearInit(EnBox* this, PlayState* play) {
    if (func_8005B198() == this->dyna.actor.category || this->unk_1A8 != 0) {
        EnBox_SetupAction(this, EnBox_AppearAnimation);
        this->unk_1A8 = 0;
        Actor_Spawn(&play->actorCtx, play, ACTOR_DEMO_KANKYO, this->dyna.actor.home.pos.x, this->dyna.actor.home.pos.y,
                    this->dyna.actor.home.pos.z, 0, 0, 0, DEMOKANKYO_SPARKLES);
        Audio_PlaySfxGeneral(NA_SE_EV_TRE_BOX_APPEAR, &this->dyna.actor.projectedPos, 4, &gSfxDefaultFreqAndVolScale,
                             &gSfxDefaultFreqAndVolScale, &gSfxDefaultReverb);
    }
}

void EnBox_AppearAnimation(EnBox* this, PlayState* play) {
    DynaPoly_EnableCollision(play, &play->colCtx.dyna, this->dyna.bgId);

    if (this->unk_1A8 < 0) {
        this->unk_1A8++;
    } else if (this->unk_1A8 < 40) {
        this->unk_1A8++;
        this->dyna.actor.world.pos.y += 1.25f;
    } else if (this->unk_1A8 < 60) {
        this->alpha += 12;
        this->unk_1A8++;
        this->dyna.actor.world.pos.y = this->dyna.actor.home.pos.y;
    } else {
        EnBox_SetupAction(this, EnBox_WaitOpen);
    }
}

/**
 * Chest is ready to be open
 */
void EnBox_WaitOpen(EnBox* this, PlayState* play) {
    ItemQuery q;
    f32 frameCount;
    AnimationHeader* anim;
    s32 linkAge;
    s32 pad;
    Vec3f sp4C;
    Player* player;

    this->alpha = 255;
    this->movementFlags |= ENBOX_MOVE_IMMOBILE;
    if (this->unk_1F4 != 0) { // unk_1F4 is modified by player code
        linkAge = gOotSave.linkAge;
        anim = sAnimations[(this->unk_1F4 < 0 ? 2 : 0) + linkAge];
        frameCount = Animation_GetLastFrame(anim);
        Animation_Change(&this->skelanime, anim, 1.5f, 0, frameCount, ANIMMODE_ONCE, 0.0f);
        EnBox_SetupAction(this, EnBox_Open);
        if (this->unk_1F4 > 0) {
            switch (this->type) {
                case ENBOX_TYPE_SMALL:
                case ENBOX_TYPE_6:
                case ENBOX_TYPE_ROOM_CLEAR_SMALL:
                case ENBOX_TYPE_SWITCH_FLAG_FALL_SMALL:
                    break;
                default:
                    Actor_SpawnAsChild(&play->actorCtx, &this->dyna.actor, play, ACTOR_DEMO_TRE_LGT,
                                       this->dyna.actor.world.pos.x, this->dyna.actor.world.pos.y,
                                       this->dyna.actor.world.pos.z, this->dyna.actor.shape.rot.x,
                                       this->dyna.actor.shape.rot.y, this->dyna.actor.shape.rot.z, 0xFFFF);
                    Audio_PlayFanfare(NA_BGM_OPEN_TRE_BOX | 0x900);
            }
        }
        PRINTF("Actor_Environment_Tbox_On() %d\n", PARAMS_GET_U(this->dyna.actor.params, 0, 5));
        Flags_SetTreasure(play, PARAMS_GET_U(this->dyna.actor.params, 0, 5));
    } else {
        player = GET_PLAYER(play);
        Actor_WorldToActorCoords(&this->dyna.actor, &sp4C, &player->actor.world.pos);
        if (sp4C.z > -50.0f && sp4C.z < 0.0f && fabsf(sp4C.y) < 10.0f && fabsf(sp4C.x) < 20.0f &&
            Player_IsFacingActor(&this->dyna.actor, 0x3000, play)) {
            EnBox_ItemQuery(this, play, &q);
            Actor_OfferGetItemQueryChest(&this->dyna.actor, play, &q, 50.f, 10.f);
        }
        if (Flags_GetTreasure(play, PARAMS_GET_U(this->dyna.actor.params, 0, 5))) {
            EnBox_SetupAction(this, EnBox_Open);
        }
    }
}

/**
 * Plays an animation to its end, playing sound effects at key points
 */
void EnBox_Open(EnBox* this, PlayState* play) {
    u16 sfxId;

    this->dyna.actor.flags &= ~ACTOR_FLAG_REACT_TO_LENS;

    if (SkelAnime_Update(&this->skelanime)) {
        if (this->unk_1F4 > 0) {
            if (this->unk_1F4 < 120) {
                this->unk_1F4++;
            } else {
                Math_StepToF(&this->unk_1B0, 0.0f, 0.05f);
            }
        } else {
            if (this->unk_1F4 > -120) {
                this->unk_1F4--;
            } else {
                Math_StepToF(&this->unk_1B0, 0.0f, 0.05f);
            }
        }
    } else {
        sfxId = 0;

        if (Animation_OnFrame(&this->skelanime, 30.0f)) {
            sfxId = NA_SE_EV_TBOX_UNLOCK;
        } else if (Animation_OnFrame(&this->skelanime, 90.0f)) {
            sfxId = NA_SE_EV_TBOX_OPEN;
        }

        if (sfxId != 0) {
            Audio_PlaySfxGeneral(sfxId, &this->dyna.actor.projectedPos, 4, &gSfxDefaultFreqAndVolScale,
                                 &gSfxDefaultFreqAndVolScale, &gSfxDefaultReverb);
        }

        if (this->skelanime.jointTable[3].z > 0) {
            this->unk_1B0 = (0x7D00 - this->skelanime.jointTable[3].z) * 0.00006f;
            if (this->unk_1B0 < 0.0f) {
                this->unk_1B0 = 0.0f;
            } else if (this->unk_1B0 > 1.0f) {
                this->unk_1B0 = 1.0f;
            }
        }
    }
}

void EnBox_SpawnIceSmoke(EnBox* this, PlayState* play) {
    Vec3f pos;
    Vec3f vel = { 0.0f, 1.0f, 0.0f };
    Vec3f accel = { 0.0f, 0.0f, 0.0f };
    f32 f0;

    this->iceSmokeTimer++;
    Actor_PlaySfx_Flagged(&this->dyna.actor, NA_SE_EN_MIMICK_BREATH - SFX_FLAG);
    if (Rand_ZeroOne() < 0.3f) {
        f0 = 2.0f * Rand_ZeroOne() - 1.0f;
        pos = this->dyna.actor.world.pos;
        if (this->type == ENBOX_TYPE_SMALL || this->type == ENBOX_TYPE_6 || this->type == ENBOX_TYPE_ROOM_CLEAR_SMALL ||
            this->type == ENBOX_TYPE_SWITCH_FLAG_FALL_SMALL) {
            pos.x += f0 * 10.0f * Math_SinS(this->dyna.actor.world.rot.y + 0x4000);
            pos.z += f0 * 10.0f * Math_CosS(this->dyna.actor.world.rot.y + 0x4000);
            f0 = 2.0f * Rand_ZeroOne() - 1.0f;
            vel.x = f0 * 0.8f * Math_SinS(this->dyna.actor.world.rot.y);
            vel.y = 1.8f;
            vel.z = f0 * 0.8f * Math_CosS(this->dyna.actor.world.rot.y);
        } else {
            pos.x += f0 * 20.0f * Math_SinS(this->dyna.actor.world.rot.y + 0x4000);
            pos.z += f0 * 20.0f * Math_CosS(this->dyna.actor.world.rot.y + 0x4000);
            f0 = 2.0f * Rand_ZeroOne() - 1.0f;
            vel.x = f0 * 1.6f * Math_SinS(this->dyna.actor.world.rot.y);
            vel.y = 1.8f;
            vel.z = f0 * 1.6f * Math_CosS(this->dyna.actor.world.rot.y);
        }
        EffectSsIceSmoke_Spawn(play, &pos, &vel, &accel, 150);
    }
}

void EnBox_Update(Actor* thisx, PlayState* play) {
    EnBox* this = (EnBox*)thisx;

    if (this->movementFlags & ENBOX_MOVE_STICK_TO_GROUND) {
        this->movementFlags &= ~ENBOX_MOVE_STICK_TO_GROUND;
        EnBox_ClipToGround(this, play);
    }

    this->actionFunc(this, play);

    if (!(this->movementFlags & ENBOX_MOVE_IMMOBILE)) {
        Actor_MoveXZGravity(&this->dyna.actor);
        Actor_UpdateBgCheckInfo(play, &this->dyna.actor, 0.0f, 0.0f, 0.0f,
                                UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_3 | UPDBGCHECKINFO_FLAG_4);
    }

    switch (this->type) {
        case ENBOX_TYPE_SMALL:
        case ENBOX_TYPE_6:
        case ENBOX_TYPE_ROOM_CLEAR_SMALL:
        case ENBOX_TYPE_SWITCH_FLAG_FALL_SMALL:
            Actor_SetFocus(&this->dyna.actor, 20.0f);
            break;
        default:
            Actor_SetFocus(&this->dyna.actor, 40.0f);
    }

    if (sChestItems[PARAMS_GET_U(this->dyna.actor.params, 5, 7)] == GI_OOT_TRAP_ICE && this->actionFunc == EnBox_Open &&
        this->skelanime.curFrame > 45 && this->iceSmokeTimer < 100) {
        EnBox_SpawnIceSmoke(this, play);
    }
}

void EnBox_PostLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* rot, void* thisx, Gfx** gfx) {
    EnBox* this = (EnBox*)thisx;
    s32 pad;

    if (limbIndex == 1) {
        MATRIX_FINALIZE_AND_LOAD((*gfx)++, play->state.gfxCtx, "../z_en_box.c", 1492);
        if (this->type != ENBOX_TYPE_DECORATED_BIG) {
            gSPDisplayList((*gfx)++, gTreasureChestChestFrontDL);
        } else {
            gSPDisplayList((*gfx)++, gTreasureChestBossKeyChestFrontDL);
        }
    } else if (limbIndex == 3) {
        MATRIX_FINALIZE_AND_LOAD((*gfx)++, play->state.gfxCtx, "../z_en_box.c", 1502);
        if (this->type != ENBOX_TYPE_DECORATED_BIG) {
            gSPDisplayList((*gfx)++, gTreasureChestChestSideAndLidDL);
        } else {
            gSPDisplayList((*gfx)++, gTreasureChestBossKeyChestSideAndTopDL);
        }
    }
}

Gfx* EnBox_EmptyDList(GraphicsContext* gfxCtx) {
    Gfx* dListHead;
    Gfx* dList;

    dList = GRAPH_ALLOC(gfxCtx, sizeof(Gfx));
    ASSERT(dList != NULL, "gfxp != NULL", "../z_en_box.c", 1528);

    dListHead = dList;
    gSPEndDisplayList(dListHead++);

    return dList;
}

// set render mode with a focus on transparency
Gfx* func_809CA4A0(GraphicsContext* gfxCtx) {
    Gfx* dList;
    Gfx* dListHead;

    dListHead = GRAPH_ALLOC(gfxCtx, 2 * sizeof(Gfx));
    ASSERT(dListHead != NULL, "gfxp != NULL", "../z_en_box.c", 1546);

    dList = dListHead;
    gDPSetRenderMode(dListHead++, G_RM_FOG_SHADE_A,
                     AA_EN | Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL |
                         GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
    gSPEndDisplayList(dListHead++);

    return dList;
}

Gfx* func_809CA518(GraphicsContext* gfxCtx) {
    Gfx* dList;
    Gfx* dListHead;

    dListHead = GRAPH_ALLOC(gfxCtx, 2 * sizeof(Gfx));
    ASSERT(dListHead != NULL, "gfxp != NULL", "../z_en_box.c", 1564);

    dList = dListHead;
    gDPSetRenderMode(dListHead++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
    gSPEndDisplayList(dListHead++);

    return dList;
}

void EnBox_Draw(Actor* thisx, PlayState* play) {
    EnBox* this = (EnBox*)thisx;

    OPEN_DISPS(play->state.gfxCtx, "../z_en_box.c", 1581);

    /*
    this->dyna.actor.flags & ACTOR_FLAG_REACT_TO_LENS is set by Init (if type is 4 or 6)
    and cleared by Open
    */
    if ((this->alpha == 255 && !(this->type == ENBOX_TYPE_4 || this->type == ENBOX_TYPE_6)) ||
        (!CHECK_FLAG_ALL(this->dyna.actor.flags, ACTOR_FLAG_REACT_TO_LENS) &&
         (this->type == ENBOX_TYPE_4 || this->type == ENBOX_TYPE_6))) {
        gDPPipeSync(POLY_OPA_DISP++);
        gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
        gSPSegment(POLY_OPA_DISP++, 0x08, EnBox_EmptyDList(play->state.gfxCtx));
        Gfx_SetupDL_25Opa(play->state.gfxCtx);
        POLY_OPA_DISP = SkelAnime_Draw(play, this->skelanime.skeleton, this->skelanime.jointTable, NULL,
                                       EnBox_PostLimbDraw, this, POLY_OPA_DISP);
    } else if (this->alpha != 0) {
        gDPPipeSync(POLY_XLU_DISP++);
        Gfx_SetupDL_25Xlu(play->state.gfxCtx);
        gDPSetEnvColor(POLY_XLU_DISP++, 0, 0, 0, this->alpha);
        if (this->type == ENBOX_TYPE_4 || this->type == ENBOX_TYPE_6) {
            gSPSegment(POLY_XLU_DISP++, 0x08, func_809CA518(play->state.gfxCtx));
        } else {
            gSPSegment(POLY_XLU_DISP++, 0x08, func_809CA4A0(play->state.gfxCtx));
        }
        POLY_XLU_DISP = SkelAnime_Draw(play, this->skelanime.skeleton, this->skelanime.jointTable, NULL,
                                       EnBox_PostLimbDraw, this, POLY_XLU_DISP);
    }

    CLOSE_DISPS(play->state.gfxCtx, "../z_en_box.c", 1639);
}
