/*
 * File: z_en_box.c
 * Overlay: ovl_En_Box
 * Description: Chest
 */

#include "z_en_box.h"
#include "assets/objects/gameplay_keep/gameplay_keep.h"
#include "assets/objects/object_box/object_box.h"
#include "overlays/actors/ovl_En_Elforg/z_en_elforg.h"

#define FLAGS 0x00000000

/*
set on init unless treasure flag is set
if clear, chest moves (Actor_MoveForward) (falls, likely)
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
#define ENBOX_MOVE_0x20 (1 << 5)
#define ENBOX_MOVE_0x40 (1 << 6)
#define ENBOX_MOVE_0x80 (1 << 7)

void EnBox_Init(Actor* thisx, PlayState* play);
void EnBox_Destroy(Actor* thisx, PlayState* play);
void EnBox_Update(Actor* thisx, PlayState* play);
void EnBox_Draw(Actor* thisx, PlayState* play);

void EnBox_FallOnSwitchFlag(EnBox* this, PlayState* play);
void EnBox_AppearSwitchFlag(EnBox* this, PlayState* play);
void EnBox_AppearOnRoomClear(EnBox* this, PlayState* play);
void func_80868AFC(EnBox* this, PlayState* play);
void func_80868B74(EnBox* this, PlayState* play);
void EnBox_WaitOpen(EnBox* this, PlayState* play);
void EnBox_Open(EnBox* this, PlayState* play);

void func_80867FBC(struct_80867BDC_a0* arg0, PlayState* play, s32 arg2);
void func_80867FE4(struct_80867BDC_a0* arg0, PlayState* play);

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

static const u16 sChestItems[0x80] = {
    /* 0x00 */ GI_NONE,
    /* 0x01 */ GI_MM_RUPEE_GREEN, // GI_RUPEE_GREEN
    /* 0x02 */ GI_MM_RUPEE_BLUE, // GI_RUPEE_BLUE
    /* 0x03 */ GI_MM_RUPEE_RED_10, // GI_RUPEE_10
    /* 0x04 */ GI_MM_RUPEE_RED, // GI_RUPEE_RED
    /* 0x05 */ GI_MM_RUPEE_PURPLE, // GI_RUPEE_PURPLE
    /* 0x06 */ GI_MM_RUPEE_SILVER, // GI_RUPEE_SILVER
    /* 0x07 */ GI_MM_RUPEE_GOLD, // GI_RUPEE_HUGE
    /* 0x08 */ GI_MM_WALLET2, // GI_WALLET_ADULT
    /* 0x09 */ GI_MM_WALLET3, // GI_WALLET_GIANT
    /* 0x0A */ GI_MM_RECOVERY_HEART, // GI_RECOVERY_HEART
    /* 0x0B */ GI_MM_RECOVERY_HEART, // GI_0B
    /* 0x0C */ GI_MM_HEART_PIECE, // GI_HEART_PIECE
    /* 0x0D */ GI_MM_HEART_CONTAINER, // GI_HEART_CONTAINER
    /* 0x0E */ GI_MM_MAGIC_JAR_SMALL, // GI_MAGIC_JAR_SMALL
    /* 0x0F */ GI_MM_MAGIC_JAR_LARGE, // GI_MAGIC_JAR_BIG
    /* 0x10 */ GI_MM_RECOVERY_HEART, // GI_10
    /* 0x11 */ GI_MM_STRAY_FAIRY, // GI_STRAY_FAIRY
    /* 0x12 */ GI_MM_RECOVERY_HEART, // GI_12
    /* 0x13 */ GI_MM_RECOVERY_HEART, // GI_13
    /* 0x14 */ GI_MM_BOMB, // GI_BOMBS_1
    /* 0x15 */ GI_MM_BOMBS_5, // GI_BOMBS_5
    /* 0x16 */ GI_MM_BOMBS_10, // GI_BOMBS_10
    /* 0x17 */ GI_MM_BOMBS_20, // GI_BOMBS_20
    /* 0x18 */ GI_MM_BOMBS_30, // GI_BOMBS_30
    /* 0x19 */ GI_MM_STICK, // GI_DEKU_STICKS_1
    /* 0x1A */ GI_MM_BOMBCHU_10, // GI_BOMBCHUS_10
    /* 0x1B */ GI_MM_BOMB_BAG, // GI_BOMB_BAG_20
    /* 0x1C */ GI_MM_BOMB_BAG2, // GI_BOMB_BAG_30
    /* 0x1D */ GI_MM_BOMB_BAG3, // GI_BOMB_BAG_40
    /* 0x1E */ GI_MM_ARROWS_10, // GI_ARROWS_10
    /* 0x1F */ GI_MM_ARROWS_30, // GI_ARROWS_30
    /* 0x20 */ GI_MM_ARROWS_40, // GI_ARROWS_40
    /* 0x21 */ GI_MM_UNK_21, // GI_ARROWS_50
    /* 0x22 */ GI_MM_BOW, // GI_QUIVER_30
    /* 0x23 */ GI_MM_QUIVER2, // GI_QUIVER_40
    /* 0x24 */ GI_MM_QUIVER3, // GI_QUIVER_50
    /* 0x25 */ GI_MM_ARROW_FIRE, // GI_ARROW_FIRE
    /* 0x26 */ GI_MM_ARROW_ICE, // GI_ARROW_ICE
    /* 0x27 */ GI_MM_ARROW_LIGHT, // GI_ARROW_LIGHT
    /* 0x28 */ GI_MM_NUT, // GI_DEKU_NUTS_1
    /* 0x29 */ GI_MM_NUTS_5, // GI_DEKU_NUTS_5
    /* 0x2A */ GI_MM_NUTS_10, // GI_DEKU_NUTS_10
    /* 0x2B */ GI_MM_UNK_2B, // GI_2B
    /* 0x2C */ GI_MM_UNK_2C, // GI_2C
    /* 0x2D */ GI_MM_UNK_2D, // GI_2D
    /* 0x2E */ GI_MM_BOMBCHU_20, // GI_BOMBCHUS_20
    /* 0x2F */ GI_MM_UNK_2F, // GI_2F
    /* 0x30 */ GI_MM_UNK_30, // GI_30
    /* 0x31 */ GI_MM_UNK_31, // GI_31
    /* 0x32 */ GI_MM_SHIELD_HERO, // GI_SHIELD_HERO
    /* 0x33 */ GI_MM_SHIELD_MIRROR, // GI_SHIELD_MIRROR
    /* 0x34 */ GI_MM_POWDER_KEG, // GI_POWDER_KEG
    /* 0x35 */ GI_MM_MAGIC_BEAN, // GI_MAGIC_BEANS
    /* 0x36 */ GI_MM_BOMBCHU, // GI_BOMBCHUS_1
    /* 0x37 */ GI_MM_SWORD_KOKIRI, // GI_SWORD_KOKIRI
    /* 0x38 */ GI_MM_SWORD_RAZOR, // GI_SWORD_RAZOR
    /* 0x39 */ GI_MM_SWORD_GILDED, // GI_SWORD_GILDED
    /* 0x3A */ GI_MM_BOMBCHU_5, // GI_BOMBCHUS_5
    /* 0x3B */ GI_MM_GREAT_FAIRY_SWORD, // GI_SWORD_GREAT_FAIRY
    /* 0x3C */ GI_MM_SMALL_KEY, // GI_KEY_SMALL
    /* 0x3D */ GI_MM_BOSS_KEY, // GI_KEY_BOSS
    /* 0x3E */ GI_MM_MAP, // GI_MAP
    /* 0x3F */ GI_MM_COMPASS, // GI_COMPASS
    /* 0x40 */ GI_NONE, // GI_40
    /* 0x41 */ GI_MM_HOOKSHOT, // GI_HOOKSHOT
    /* 0x42 */ GI_MM_LENS, // GI_LENS_OF_TRUTH
    /* 0x43 */ GI_MM_PICTOGRAPH_BOX, // GI_PICTOGRAPH_BOX
    /* 0x44 */ GI_MM_PICTOGRAPH_BOX, // GI_44
    /* 0x45 */ GI_MM_RECOVERY_HEART, // GI_45
    /* 0x46 */ GI_NONE, // GI_46
    /* 0x47 */ GI_NONE, // GI_47
    /* 0x48 */ GI_NONE, // GI_48
    /* 0x49 */ GI_NONE, // GI_49
    /* 0x4A */ GI_NONE, // GI_4A
    /* 0x4B */ GI_NONE, // GI_4B
    /* 0x4C */ GI_MM_OCARINA_OF_TIME, // GI_OCARINA_OF_TIME
    /* 0x4D */ GI_NONE, // GI_4D
    /* 0x4E */ GI_NONE, // GI_4E
    /* 0x4F */ GI_NONE, // GI_4F
    /* 0x50 */ GI_MM_BOMBER_NOTEBOOK, // GI_BOMBERS_NOTEBOOK
    /* 0x51 */ GI_NONE, // GI_51
    /* 0x52 */ GI_NONE, // GI_SKULL_TOKEN
    /* 0x53 */ GI_NONE, // GI_53
    /* 0x54 */ GI_NONE, // GI_54
    /* 0x55 */ GI_MM_REMAINS_ODOLWA, // GI_REMAINS_ODOLWA
    /* 0x56 */ GI_MM_REMAINS_GOHT, // GI_REMAINS_GOHT
    /* 0x57 */ GI_MM_REMAINS_GYORG, // GI_REMAINS_GYORG
    /* 0x58 */ GI_MM_REMAINS_TWINMOLD, // GI_REMAINS_TWINMOLD
    /* 0x59 */ GI_MM_BOTTLE_POTION_RED, // GI_POTION_RED_BOTTLE
    /* 0x5A */ GI_MM_BOTTLE_EMPTY, // GI_BOTTLE
    /* 0x5B */ GI_MM_POTION_RED, // GI_POTION_RED
    /* 0x5C */ GI_MM_POTION_GREEN, // GI_POTION_GREEN
    /* 0x5D */ GI_MM_POTION_BLUE, // GI_POTION_BLUE
    /* 0x5E */ GI_MM_FAIRY, // GI_FAIRY
    /* 0x5F */ GI_NONE, // GI_DEKU_PRINCESS
    /* 0x60 */ GI_MM_BOTTLE_MILK, // GI_MILK_BOTTLE
    /* 0x61 */ GI_NONE, // GI_MILK_HALF
    /* 0x62 */ GI_MM_FISH, // GI_FISH
    /* 0x63 */ GI_MM_BUGS, // GI_BUG
    /* 0x64 */ GI_MM_BLUE_FIRE, // GI_BLUE_FIRE
    /* 0x65 */ GI_MM_POE, // GI_POE
    /* 0x66 */ GI_MM_BIG_POE, // GI_BIG_POE
    /* 0x67 */ GI_NONE, // GI_SPRING_WATER
    /* 0x68 */ GI_NONE, // GI_HOT_SPRING_WATER
    /* 0x69 */ GI_NONE, // GI_ZORA_EGG
    /* 0x6A */ GI_MM_BOTTLED_GOLD_DUST, // GI_GOLD_DUST
    /* 0x6B */ GI_NONE, // GI_MUSHROOM
    /* 0x6C */ GI_NONE, // GI_6C
    /* 0x6D */ GI_MM_BOTTLE_EMPTY, // GI_6D
    /* 0x6E */ GI_MM_SEAHORSE2, // GI_SEAHORSE
    /* 0x6F */ GI_MM_BOTTLE_CHATEAU, // GI_CHATEAU_BOTTLE
    /* 0x70 */ GI_NONE, // GI_HYLIAN_LOACH
    /* 0x71 */ GI_NONE, // GI_71
    /* 0x72 */ GI_NONE, // GI_72
    /* 0x73 */ GI_NONE, // GI_73
    /* 0x74 */ GI_NONE, // GI_74
    /* 0x75 */ GI_NONE, // GI_75
    /* 0x76 */ GI_OOT_TRAP_ICE, // GI_ICE_TRAP
    /* 0x77 */ GI_NONE, // GI_77
    /* 0x78 */ GI_MM_MASK_DEKU, // GI_MASK_DEKU
    /* 0x79 */ GI_MM_MASK_GORON, // GI_MASK_GORON
    /* 0x7A */ GI_MM_MASK_ZORA, // GI_MASK_ZORA
    /* 0x7B */ GI_MM_MASK_FIERCE_DEITY, // GI_MASK_FIERCE_DEITY
    /* 0x7C */ GI_MM_MASK_CAPTAIN, // GI_MASK_CAPTAIN
    /* 0x7D */ GI_MM_MASK_GIANT, // GI_MASK_GIANT
    /* 0x7E */ GI_MM_MASK_ALL_NIGHT, // GI_MASK_ALL_NIGHT
    /* 0x7F */ GI_MM_MASK_BUNNY, // GI_MASK_BUNNY
};

static InitChainEntry sInitChain[] = {
    ICHAIN_U8(attentionRangeType, ATTENTION_RANGE_0, ICHAIN_STOP),
};

void EnBox_SetupAction(EnBox* this, EnBoxActionFunc func) {
    this->actionFunc = func;
}

void func_80867BDC(struct_80867BDC_a0* arg0, PlayState* play, Vec3f* pos) {
    arg0->pos = *pos;
    arg0->unk_0C = NULL;
    arg0->unk_10 = NULL;
    arg0->unk_14 = 0;
    arg0->unk_18 = 0;
    arg0->unk_1C = 0;
}

void func_80867C14(struct_80867BDC_a0* arg0, PlayState* play) {
    arg0->unk_18++;
    if (arg0->unk_18 > 85) {
        arg0->unk_18 = 85;
    }
    if (arg0->unk_18 != 85) {
        arg0->unk_1C = arg0->unk_18 - 28;
        if (arg0->unk_18 - 28 < 0) {
            arg0->unk_1C = 0;
        }
    } else {
        arg0->unk_1C++;
        if (arg0->unk_1C > 85) {
            func_80867FE4(arg0, play);
        }
    }
    arg0->unk_14++;
}

void func_80867C8C(struct_80867BDC_a0* arg0, PlayState* play) {
    s32 temp_s6 = arg0->unk_18 - arg0->unk_1C;
    s32 i;
    s32 pad;

    if (temp_s6 > 0) {
        OPEN_DISPS(play->state.gfxCtx);

        Matrix_Push();
        for (i = 0; i < temp_s6; i++) {
            f32 temp_f0 = (f32)i / temp_s6;
            s16 temp_s0 = ((f32)arg0->unk_18 - arg0->unk_1C) * temp_f0 + arg0->unk_1C;
            f32 temp_f24 = 1.0f - (temp_s0 * (1 / 85.0f));
            f32 temp_f26 = Rand_ZeroOne() * 0.03f * temp_f0 * temp_f24;
            f32 temp_f28;
            f32 temp_f30 = Math_SinS(temp_s0 * 0x9A6) * 45.0f + arg0->pos.x;
            f32 phi_f24;

            if (arg0->unk_20 != 0) {
                phi_f24 = arg0->pos.y - (0.03f * temp_s0) - (0.01f * temp_s0 * temp_s0);
            } else {
                phi_f24 = arg0->pos.y + (0.03f * temp_s0) + (0.01f * temp_s0 * temp_s0);
            }
            temp_f28 = (Math_CosS(temp_s0 * 0x9A6) * 45.0f) + arg0->pos.z;
            Matrix_Translate(2.0f * Rand_Centered() + temp_f30, 2.0f * Rand_Centered() + phi_f24,
                             2.0f * Rand_Centered() + temp_f28, MTXMODE_NEW);
            Matrix_Scale(temp_f26, temp_f26, temp_f26, MTXMODE_APPLY);
            gDPSetPrimColor(POLY_XLU_DISP++, 0, 0x80, 255, 255, 255, 255);
            gDPSetEnvColor(POLY_XLU_DISP++, 255, 150, 0, 255);
            Gfx_SetupDL_25Xlu(play->state.gfxCtx);
            Matrix_Mult(&play->billboardMtxF, MTXMODE_APPLY);
            MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, play->state.gfxCtx);
            gSPDisplayList(POLY_XLU_DISP++, gEffFlash1DL);
        }
        Matrix_Pop();
        gSPMatrix(POLY_XLU_DISP++, &gIdentityMtx, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        CLOSE_DISPS(play->state.gfxCtx);
    }
}

void func_80867FBC(struct_80867BDC_a0* arg0, PlayState* play, s32 arg2) {
    arg0->unk_0C = func_80867C14;
    arg0->unk_10 = func_80867C8C;
    arg0->unk_20 = arg2;
}

void func_80867FE4(struct_80867BDC_a0* arg0, PlayState* play) {
    arg0->unk_0C = NULL;
    arg0->unk_10 = NULL;
    func_80867BDC(arg0, play, &arg0->pos);
}

void EnBox_ClipToGround(EnBox* this, PlayState* play) {
    s32 pad;
    CollisionPoly* poly;
    s32 bgId;
    Vec3f pos;
    f32 floorHeight;

    if (!(this->movementFlags & ENBOX_MOVE_0x80)) {
        pos = this->dyna.actor.world.pos;
        pos.y += 1.0f;
        floorHeight = BgCheck_EntityRaycastFloor5(&play->colCtx, &poly, &bgId, &this->dyna.actor, &pos);
        if (floorHeight != BGCHECK_Y_MIN) {
            this->dyna.actor.world.pos.y = floorHeight;
            this->dyna.actor.floorHeight = floorHeight;
        }
    }
}

void EnBox_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnBox* this = (EnBox*)thisx;
    s16 csId;
    CollisionHeader* colHeader;
    f32 startFrame;
    f32 endFrame;

    colHeader = NULL;
    startFrame = 0.0f;
    endFrame = Animation_GetLastFrame(&gBoxChestOpenAnim);
    Actor_ProcessInitChain(&this->dyna.actor, sInitChain);
    DynaPolyActor_Init(&this->dyna, 0);
    CollisionHeader_GetVirtual(&gBoxChestCol, &colHeader);

    this->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &this->dyna.actor, colHeader);
    this->movementFlags = 0;
    this->type = ENBOX_GET_TYPE(&this->dyna.actor);
    this->iceSmokeTimer = 0;
    this->unk_1F3 = 0;
    this->dyna.actor.gravity = -5.5f;
    this->dyna.actor.terminalVelocity = -50.0f;
    this->switchFlag = ENBOX_GET_SWITCH_FLAG(&this->dyna.actor);
    this->dyna.actor.floorHeight = this->dyna.actor.world.pos.y;
    if (this->dyna.actor.world.rot.x == 180) {
        this->movementFlags |= ENBOX_MOVE_0x80;
        this->dyna.actor.world.rot.x = 0x7FFF;
        this->collectableFlag = 0;
    } else {
        DynaPoly_DisableCeilingCollision(play, &play->colCtx.dyna, this->dyna.bgId);
        this->collectableFlag = (this->dyna.actor.world.rot.x & 0x7F);
        this->dyna.actor.world.rot.x = 0;
    }
    thisx->shape.rot.x = this->dyna.actor.world.rot.x;
    this->getItemId = sChestItems[ENBOX_GET_ITEM(thisx)];

    if (Flags_GetTreasure(play, ENBOX_GET_CHEST_FLAG(&this->dyna.actor)) || this->getItemId == GI_NONE) {
        this->alpha = 255;
        this->iceSmokeTimer = 100;
        EnBox_SetupAction(this, EnBox_Open);
        this->movementFlags |= ENBOX_MOVE_STICK_TO_GROUND;
        startFrame = endFrame;
    } else if (((this->type == ENBOX_TYPE_BIG_SWITCH_FLAG_FALL) || (this->type == ENBOX_TYPE_SMALL_SWITCH_FLAG_FALL)) &&
               !Flags_GetSwitch(play, this->switchFlag)) {
        DynaPoly_DisableCollision(play, &play->colCtx.dyna, this->dyna.bgId);
        if (Rand_ZeroOne() < 0.5f) {
            this->movementFlags |= ENBOX_MOVE_FALL_ANGLE_SIDE;
        }
        this->unk_1A0 = -12;
        EnBox_SetupAction(this, EnBox_FallOnSwitchFlag);
        this->alpha = 0;
        this->movementFlags |= ENBOX_MOVE_IMMOBILE;
        this->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    } else if (((this->type == ENBOX_TYPE_BIG_ROOM_CLEAR) || (this->type == ENBOX_TYPE_SMALL_ROOM_CLEAR)) &&
               !Flags_GetClear(play, this->dyna.actor.room)) {
        EnBox_SetupAction(this, EnBox_AppearOnRoomClear);
        DynaPoly_DisableCollision(play, &play->colCtx.dyna, this->dyna.bgId);
        if (this->movementFlags & ENBOX_MOVE_0x80) {
            this->dyna.actor.world.pos.y = this->dyna.actor.home.pos.y + 50.0f;
        } else {
            this->dyna.actor.world.pos.y = this->dyna.actor.home.pos.y - 50.0f;
        }
        this->alpha = 0;
        this->movementFlags |= ENBOX_MOVE_IMMOBILE;
        this->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    } else if ((this->type == ENBOX_TYPE_BIG_SONG_ZELDAS_LULLABY) || (this->type == ENBOX_TYPE_BIG_SONG_SUNS)) {

    } else if (((this->type == ENBOX_TYPE_BIG_SWITCH_FLAG) || (this->type == ENBOX_TYPE_SMALL_SWITCH_FLAG)) &&
               !Flags_GetSwitch(play, this->switchFlag)) {
        EnBox_SetupAction(this, EnBox_AppearSwitchFlag);
        DynaPoly_DisableCollision(play, &play->colCtx.dyna, this->dyna.bgId);
        if (this->movementFlags & ENBOX_MOVE_0x80) {
            this->dyna.actor.world.pos.y = this->dyna.actor.home.pos.y + 50.0f;
        } else {
            this->dyna.actor.world.pos.y = this->dyna.actor.home.pos.y - 50.0f;
        }
        this->alpha = 0;
        this->movementFlags |= ENBOX_MOVE_IMMOBILE;
        this->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    } else {
        if ((this->type == ENBOX_TYPE_BIG_INVISIBLE) || (this->type == ENBOX_TYPE_SMALL_INVISIBLE)) {
            this->dyna.actor.flags |= ACTOR_FLAG_REACT_TO_LENS;
        }
        EnBox_SetupAction(this, EnBox_WaitOpen);
        this->movementFlags |= ENBOX_MOVE_IMMOBILE;
        this->movementFlags |= ENBOX_MOVE_STICK_TO_GROUND;
    }

    if ((this->getItemId == GI_MM_STRAY_FAIRY) && !Flags_GetTreasure(play, ENBOX_GET_CHEST_FLAG(&this->dyna.actor))) {
        this->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    }

    this->dyna.actor.shape.rot.y += 0x8000;
    this->dyna.actor.home.rot.z = this->dyna.actor.world.rot.z = this->dyna.actor.shape.rot.z = 0;

    SkelAnime_Init(play, &this->skelAnime, &gBoxChestSkel, &gBoxChestOpenAnim, this->jointTable, this->morphTable,
                   OBJECT_BOX_CHEST_LIMB_MAX);
    Animation_Change(&this->skelAnime, &gBoxChestOpenAnim, 1.5f, startFrame, endFrame, ANIMMODE_ONCE, 0.0f);
    if (Actor_IsSmallChest(this)) {
        Actor_SetScale(&this->dyna.actor, 0.0075f);
        Actor_SetFocus(&this->dyna.actor, 20.0f);
    } else {
        Actor_SetScale(&this->dyna.actor, 0.01f);
        Actor_SetFocus(&this->dyna.actor, 40.0f);
    }

    this->csId1 = CS_ID_NONE;
    this->csId2 = CS_ID_NONE;
    csId = this->dyna.actor.csId;

    while (csId != CS_ID_NONE) {
        if (CutsceneManager_GetCutsceneCustomValue(csId) == 1) {
            this->csId2 = csId;
        } else {
            this->csId1 = csId;
        }
        csId = CutsceneManager_GetAdditionalCsId(csId);
    }
    func_80867BDC(&this->unk_1F4, play, &this->dyna.actor.home.pos);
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

void EnBox_SpawnDust(EnBox* this, PlayState* play) {
    s32 i;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;

    for (i = 0; i < 20; i++) {
        EnBox_RandomDustKinematic(this, &pos, &velocity, &accel);
        func_800B1280(play, &pos, &velocity, &accel, 100, 30, 15);
    }
}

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
        if (this->type == ENBOX_TYPE_BIG_SWITCH_FLAG_FALL) {
            this->dyna.actor.velocity.y = -this->dyna.actor.velocity.y * 0.55f;
        } else {
            this->dyna.actor.velocity.y = -this->dyna.actor.velocity.y * 0.65f;
        }
        if (this->dyna.actor.velocity.y < 5.5f) {
            this->dyna.actor.shape.rot.z = 0;
            this->dyna.actor.world.pos.y = this->dyna.actor.floorHeight;
            EnBox_SetupAction(this, EnBox_WaitOpen);
        }
        Audio_PlaySfx_AtPos(&this->dyna.actor.projectedPos, NA_SE_EV_TRE_BOX_BOUND);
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
    Actor_SetClosestSecretDistance(&this->dyna.actor, play);
    if (this->unk_1A0 >= 0) {
        EnBox_SetupAction(this, EnBox_Fall);
        DynaPoly_EnableCollision(play, &play->colCtx.dyna, this->dyna.bgId);
    } else if (this->unk_1A0 >= -11) {
        this->unk_1A0++;
    } else if (Flags_GetSwitch(play, this->switchFlag)) {
        this->unk_1A0++;
    }
}

void EnBox_AppearSwitchFlag(EnBox* this, PlayState* play) {
    Actor_SetClosestSecretDistance(&this->dyna.actor, play);
    if (Flags_GetSwitch(play, this->switchFlag)) {
        if (CutsceneManager_IsNext(this->csId1)) {
            CutsceneManager_StartWithPlayerCs(this->csId1, &this->dyna.actor);
            EnBox_SetupAction(this, func_80868AFC);
            this->unk_1A0 = -30;
        } else {
            CutsceneManager_Queue(this->csId1);
        }
    }
}

void EnBox_AppearOnRoomClear(EnBox* this, PlayState* play) {
    Actor_SetClosestSecretDistance(&this->dyna.actor, play);
    if (Flags_GetClearTemp(play, this->dyna.actor.room)) {
        if (CutsceneManager_IsNext(this->csId1)) {
            CutsceneManager_StartWithPlayerCs(this->csId1, &this->dyna.actor);
            Flags_SetClear(play, this->dyna.actor.room);
            EnBox_SetupAction(this, func_80868AFC);
            this->unk_1A0 = -30;
        } else {
            CutsceneManager_Queue(this->csId1);
        }
    }
}

void func_80868AFC(EnBox* this, PlayState* play) {
    if ((func_800F22C4(this->csId1, &this->dyna.actor) != 0) || (this->unk_1A0 != 0)) {
        EnBox_SetupAction(this, func_80868B74);
        this->unk_1A0 = 0;
        func_80867FBC(&this->unk_1F4, play, (this->movementFlags & ENBOX_MOVE_0x80) != 0);
        Audio_PlaySfx_AtPos(&this->dyna.actor.projectedPos, NA_SE_EV_TRE_BOX_APPEAR);
    }
}

void func_80868B74(EnBox* this, PlayState* play) {
    DynaPoly_EnableCollision(play, &play->colCtx.dyna, this->dyna.bgId);
    if (this->unk_1A0 < 0) {
        this->unk_1A0++;
    } else if (this->unk_1A0 < 40) {
        if (this->movementFlags & ENBOX_MOVE_0x80) {
            this->dyna.actor.world.pos.y -= 1.25f;
        } else {
            this->dyna.actor.world.pos.y += 1.25f;
        }
        this->unk_1A0++;
        if ((this->csId1 != CS_ID_NONE) && (CutsceneManager_GetCurrentCsId() == this->csId1)) {
            if (this->unk_1A0 == 2) {
                Player_SetCsAction(play, &this->dyna.actor, PLAYER_CSACTION_4);
            } else if (this->unk_1A0 == 22) {
                Player_SetCsAction(play, &this->dyna.actor, PLAYER_CSACTION_1);
            }
        }
    } else if (this->unk_1A0 < 60) {
        this->alpha += 12;
        this->unk_1A0++;
        this->dyna.actor.world.pos.y = this->dyna.actor.home.pos.y;
    } else {
        EnBox_SetupAction(this, EnBox_WaitOpen);
        CutsceneManager_Stop(this->dyna.actor.csId);
    }
}

void EnBox_WaitOpen(EnBox* this, PlayState* play) {
    static AnimationHeader* sBigChestAnimations[PLAYER_FORM_MAX] = {
        &gBoxBigChestOpenAdultAnim, // PLAYER_FORM_FIERCE_DEITY
        &gBoxBigChestOpenGoronAnim, // PLAYER_FORM_GORON
        &gBoxBigChestOpenAdultAnim, // PLAYER_FORM_ZORA
        &gBoxBigChestOpenDekuAnim,  // PLAYER_FORM_DEKU
        &gBoxBigChestOpenChildAnim, // PLAYER_FORM_HUMAN
    };
    s32 pad;
    AnimationHeader* anim;
    f32 endFrame;
    f32 playSpeed;

    this->alpha = 255;
    this->movementFlags |= ENBOX_MOVE_IMMOBILE;
    if ((this->unk_1EC != 0) && ((this->csId2 < 0) || (CutsceneManager_GetCurrentCsId() == this->csId2) ||
                                 (CutsceneManager_GetCurrentCsId() == CS_ID_NONE))) {
        if (this->unk_1EC < 0) {
            anim = &gBoxChestOpenAnim;
            playSpeed = 1.5f;
        } else {
            f32 sPlaybackSpeeds[PLAYER_FORM_MAX] = {
                1.5f, // PLAYER_FORM_FIERCE_DEITY
                1.0f, // PLAYER_FORM_GORON
                1.5f, // PLAYER_FORM_ZORA
                1.0f, // PLAYER_FORM_DEKU
                1.5f, // PLAYER_FORM_HUMAN
            };

            anim = sBigChestAnimations[GET_PLAYER_FORM];
            playSpeed = sPlaybackSpeeds[GET_PLAYER_FORM];
        }

        endFrame = Animation_GetLastFrame(anim);
        Animation_Change(&this->skelAnime, anim, playSpeed, 0.0f, endFrame, ANIMMODE_ONCE, 0.0f);
        EnBox_SetupAction(this, EnBox_Open);
        if (this->unk_1EC > 0) {
            Actor_SpawnAsChild(&play->actorCtx, &this->dyna.actor, play, ACTOR_DEMO_TRE_LGT,
                               this->dyna.actor.world.pos.x, this->dyna.actor.world.pos.y, this->dyna.actor.world.pos.z,
                               this->dyna.actor.shape.rot.x, this->dyna.actor.shape.rot.y, this->dyna.actor.shape.rot.z,
                               -1);
            Audio_PlayFanfare(NA_BGM_OPEN_CHEST | 0x900);
        }

        if (this->getItemId == GI_MM_STRAY_FAIRY) {
            this->movementFlags |= ENBOX_MOVE_0x20;
        } else {
            if ((this->getItemId == GI_MM_HEART_PIECE) || (this->getItemId == GI_MM_BOTTLE_EMPTY)) {
                Flags_SetCollectible(play, this->collectableFlag);
            }
            Flags_SetTreasure(play, ENBOX_GET_CHEST_FLAG(&this->dyna.actor));
        }
    } else {
        Player* player = GET_PLAYER(play);
        Vec3f offset;

        Actor_WorldToActorCoords(&this->dyna.actor, &offset, &player->actor.world.pos);
        if ((offset.z > -50.0f) && (offset.z < 0.0f) && (fabsf(offset.y) < 10.0f) && (fabsf(offset.x) < 20.0f) &&
            Player_IsFacingActor(&this->dyna.actor, 0x3000, play)) {
            if (((this->getItemId == GI_MM_HEART_PIECE) || (this->getItemId == GI_MM_BOTTLE_EMPTY)) &&
                Flags_GetCollectible(play, this->collectableFlag)) {
                this->getItemId = GI_MM_RECOVERY_HEART;
            }
            if ((this->getItemId == GI_MM_MASK_CAPTAIN) && (INV_CONTENT(ITEM_MASK_CAPTAIN) == ITEM_MASK_CAPTAIN)) {
                this->getItemId = GI_MM_RECOVERY_HEART;
            }
            if ((this->getItemId == GI_MM_MASK_GIANT) && (INV_CONTENT(ITEM_MASK_GIANT) == ITEM_MASK_GIANT)) {
                this->getItemId = GI_MM_RECOVERY_HEART;
            }
            Actor_OfferGetItemNearby(&this->dyna.actor, play, -this->getItemId);
        }
        if (Flags_GetTreasure(play, ENBOX_GET_CHEST_FLAG(&this->dyna.actor))) {
            EnBox_SetupAction(this, EnBox_Open);
        }
    }
}

void EnBox_Open(EnBox* this, PlayState* play) {
    s32 pad;

    this->dyna.actor.flags &= ~ACTOR_FLAG_REACT_TO_LENS;

    if (SkelAnime_Update(&this->skelAnime)) {
        if (this->unk_1EC > 0) {
            if (this->unk_1EC < 120) {
                this->unk_1EC++;
            } else {
                Math_StepToF(&this->unk_1A8, 0.0f, 0.05f);
            }
        } else if (this->unk_1EC > -120) {
            this->unk_1EC--;
        } else {
            Math_StepToF(&this->unk_1A8, 0.0f, 0.05f);
        }
        if (this->movementFlags & ENBOX_MOVE_0x20) {
            this->movementFlags &= ~ENBOX_MOVE_0x20;
            Actor_SpawnAsChild(&play->actorCtx, &this->dyna.actor, play, ACTOR_EN_ELFORG, this->dyna.actor.world.pos.x,
                               this->dyna.actor.world.pos.y, this->dyna.actor.world.pos.z, this->dyna.actor.world.rot.x,
                               this->dyna.actor.world.rot.y, this->dyna.actor.world.rot.z,
                               STRAY_FAIRY_PARAMS(ENBOX_GET_CHEST_FLAG(&this->dyna.actor), STRAY_FAIRY_AREA_CLOCK_TOWN,
                                                  STRAY_FAIRY_TYPE_CHEST));
        } else if (this->movementFlags & ENBOX_MOVE_0x40) {
            this->movementFlags &= ~ENBOX_MOVE_0x40;
        }
    } else {
        f32 waterSurface;
        WaterBox* waterBox;
        s32 bgId;
        u16 sfxId = 0;

        if (Animation_OnFrame(&this->skelAnime, GET_PLAYER_FORM == PLAYER_FORM_DEKU ? 14.0f : 30.0f)) {
            sfxId = NA_SE_EV_TBOX_UNLOCK;
        } else if (Animation_OnFrame(&this->skelAnime, GET_PLAYER_FORM == PLAYER_FORM_DEKU ? 15.0f : 90.0f)) {
            sfxId = NA_SE_EV_TBOX_OPEN;
        }
        if (sfxId != NA_SE_NONE) {
            Audio_PlaySfx_AtPos(&this->dyna.actor.projectedPos, sfxId);
        }
        if (this->skelAnime.jointTable[OBJECT_BOX_CHEST_LIMB_03].z > 0) {
            this->unk_1A8 = (0x7D00 - this->skelAnime.jointTable[OBJECT_BOX_CHEST_LIMB_03].z) * 0.00006f;
            if (this->unk_1A8 < 0.0f) {
                this->unk_1A8 = 0.0f;
            } else if (this->unk_1A8 > 1.0f) {
                this->unk_1A8 = 1.0f;
            }
        }
        if (WaterBox_GetSurfaceImpl(play, &play->colCtx, this->dyna.actor.world.pos.x, this->dyna.actor.world.pos.z,
                                    &waterSurface, &waterBox, &bgId) &&
            (this->dyna.actor.floorHeight < waterSurface)) {
            EffectSsBubble_Spawn(play, &this->dyna.actor.world.pos, 5.0f, 2.0f, 20.0f, 0.3f);
        }
    }
}

void EnBox_SpawnIceSmoke(EnBox* this, PlayState* play) {
    Vec3f pos;
    Vec3f velocity = { 0, 1.0f, 0 };
    Vec3f accel = { 0, 0, 0 };
    f32 randomf;

    this->iceSmokeTimer++;
    //! @bug sfxId should be NA_SE_EN_MIMICK_BREATH, but uses OoT's sfxId value
    Actor_PlaySfx_Flagged(&this->dyna.actor, NA_SE_EN_LAST3_COIL_ATTACK_OLD - SFX_FLAG);
    if (Rand_ZeroOne() < 0.3f) {
        randomf = 2.0f * Rand_ZeroOne() - 1.0f;
        pos = this->dyna.actor.world.pos;
        pos.x += randomf * 20.0f * Math_SinS(this->dyna.actor.world.rot.y + 0x4000);
        pos.z += randomf * 20.0f * Math_CosS(this->dyna.actor.world.rot.y + 0x4000);

        randomf = 2.0f * Rand_ZeroOne() - 1.0f;
        velocity.x = randomf * 1.6f * Math_SinS(this->dyna.actor.world.rot.y);
        velocity.y = 1.8f;
        velocity.z = randomf * 1.6f * Math_CosS(this->dyna.actor.world.rot.y);
        EffectSsIceSmoke_Spawn(play, &pos, &velocity, &accel, 150);
    }
}

void EnBox_Update(Actor* thisx, PlayState* play) {
    EnBox* this = (EnBox*)thisx;

    if (this->movementFlags & ENBOX_MOVE_STICK_TO_GROUND) {
        this->movementFlags &= ~ENBOX_MOVE_STICK_TO_GROUND;
        EnBox_ClipToGround(this, play);
    }
    if ((this->getItemId == GI_MM_STRAY_FAIRY) && !Flags_GetTreasure(play, ENBOX_GET_CHEST_FLAG(&this->dyna.actor))) {
        play->actorCtx.flags |= ACTORCTX_FLAG_3;
    }
    this->actionFunc(this, play);
    if (this->movementFlags & ENBOX_MOVE_0x80) {
        this->movementFlags |= ENBOX_MOVE_IMMOBILE;
    }
    if (!(this->movementFlags & ENBOX_MOVE_IMMOBILE)) {
        Actor_MoveWithGravity(&this->dyna.actor);
        Actor_UpdateBgCheckInfo(play, &this->dyna.actor, 0.0f, 0.0f, 0.0f,
                                UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_8 | UPDBGCHECKINFO_FLAG_10);
    }
    Actor_SetFocus(&this->dyna.actor, 40.0f);
    if ((this->getItemId == GI_OOT_TRAP_ICE) && (this->actionFunc == EnBox_Open) && (this->skelAnime.curFrame > 45.0f) &&
        (this->iceSmokeTimer < 100)) {
        EnBox_SpawnIceSmoke(this, play);
    }
    if (this->unk_1F4.unk_0C != NULL) {
        this->unk_1F4.unk_0C(&this->unk_1F4, play);
    }
}

void EnBox_PostLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* rot, Actor* thisx, Gfx** gfx) {
    s32 pad;
    EnBox* this = (EnBox*)thisx;

    if (limbIndex == OBJECT_BOX_CHEST_LIMB_01) {
        MATRIX_FINALIZE_AND_LOAD((*gfx)++, play->state.gfxCtx);
        if (this->type == ENBOX_TYPE_BIG_ORNATE) {
            gSPDisplayList((*gfx)++, &gBoxChestBaseOrnateDL);
        } else if (Actor_IsSmallChest(this)) {
            if (this->getItemId == GI_MM_SMALL_KEY) {
                gSPDisplayList((*gfx)++, &gBoxChestBaseGildedDL);
            } else {
                gSPDisplayList((*gfx)++, &gBoxChestBaseDL);
            }
        } else {
            gSPDisplayList((*gfx)++, &gBoxChestBaseGildedDL);
        }
    } else if (limbIndex == OBJECT_BOX_CHEST_LIMB_03) {
        MATRIX_FINALIZE_AND_LOAD((*gfx)++, play->state.gfxCtx);
        if (this->type == ENBOX_TYPE_BIG_ORNATE) {
            gSPDisplayList((*gfx)++, &gBoxChestLidOrnateDL);
        } else if (Actor_IsSmallChest(this)) {
            if (this->getItemId == GI_MM_SMALL_KEY) {
                gSPDisplayList((*gfx)++, &gBoxChestLidGildedDL);
            } else {
                gSPDisplayList((*gfx)++, &gBoxChestLidDL);
            }
        } else {
            gSPDisplayList((*gfx)++, &gBoxChestLidGildedDL);
        }
    }
}

Gfx* EnBox_SetRenderMode1(GraphicsContext* gfxCtx) {
    Gfx* gfxHead = GRAPH_ALLOC(gfxCtx, sizeof(Gfx));
    Gfx* gfx = gfxHead;

    gSPEndDisplayList(gfx++);

    return gfxHead;
}

Gfx* EnBox_SetRenderMode2(GraphicsContext* gfxCtx) {
    Gfx* gfxHead = GRAPH_ALLOC(gfxCtx, 2 * sizeof(Gfx));
    Gfx* gfx = gfxHead;

    gDPSetRenderMode(
        gfx++, AA_EN | Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL | G_RM_FOG_SHADE_A,
        AA_EN | Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL |
            GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));

    gSPEndDisplayList(gfx++);
    return gfxHead;
}

Gfx* EnBox_SetRenderMode3(GraphicsContext* gfxCtx) {
    Gfx* gfxHead = GRAPH_ALLOC(gfxCtx, 2 * sizeof(Gfx));
    Gfx* gfx = gfxHead;

    gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
    gSPEndDisplayList(gfx++);
    return gfxHead;
}

void EnBox_Draw(Actor* thisx, PlayState* play) {
    s32 pad;
    EnBox* this = (EnBox*)thisx;

    OPEN_DISPS(play->state.gfxCtx);

    if (this->unk_1F4.unk_10 != NULL) {
        this->unk_1F4.unk_10(&this->unk_1F4, play);
    }
    if (((this->alpha == 255) && (this->type != ENBOX_TYPE_BIG_INVISIBLE) &&
         (this->type != ENBOX_TYPE_SMALL_INVISIBLE)) ||
        (!CHECK_FLAG_ALL(this->dyna.actor.flags, ACTOR_FLAG_REACT_TO_LENS) &&
         ((this->type == ENBOX_TYPE_BIG_INVISIBLE) || (this->type == ENBOX_TYPE_SMALL_INVISIBLE)))) {
        gDPPipeSync(POLY_OPA_DISP++);
        gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
        gSPSegment(POLY_OPA_DISP++, 0x08, EnBox_SetRenderMode1(play->state.gfxCtx));
        Gfx_SetupDL_25Opa(play->state.gfxCtx);
        POLY_OPA_DISP = SkelAnime_Draw(play, this->skelAnime.skeleton, this->skelAnime.jointTable, NULL,
                                       EnBox_PostLimbDraw, &this->dyna.actor, POLY_OPA_DISP);
    } else if (this->alpha != 0) {
        gDPPipeSync(POLY_XLU_DISP++);
        Gfx_SetupDL_25Xlu(play->state.gfxCtx);
        gDPSetEnvColor(POLY_XLU_DISP++, 0, 0, 0, this->alpha);
        if ((this->type == ENBOX_TYPE_BIG_INVISIBLE) || (this->type == ENBOX_TYPE_SMALL_INVISIBLE)) {
            gSPSegment(POLY_XLU_DISP++, 0x08, EnBox_SetRenderMode3(play->state.gfxCtx));
        } else {
            gSPSegment(POLY_XLU_DISP++, 0x08, EnBox_SetRenderMode2(play->state.gfxCtx));
        }
        POLY_XLU_DISP = SkelAnime_Draw(play, this->skelAnime.skeleton, this->skelAnime.jointTable, NULL,
                                       EnBox_PostLimbDraw, &this->dyna.actor, POLY_XLU_DISP);
    }

    CLOSE_DISPS(play->state.gfxCtx);
}
