#ifndef SAVE_H
#define SAVE_H

#include <combo/util.h>
#include <combo/save/oot.h>
#include <combo/save/mm.h>
#include <combo/save/custom.h>

#define SAVE_MAGIC "ZELDA OOTMM SAVE"

typedef struct
{
    union
    {
        struct
        {
            char        magic[16];
            OotSave     oot;
            MmSave      mm;
            CustomSave  custom;
        };
        u8 raw[0x6000 - 4];
    };
    u32 checksum;
}
Save;

static_assert(sizeof(Save) == 0x6000, "Unexpected save size");

typedef union
{
    struct
    {
        char magic[16];
        u8   audioSetting;
        u8   zTargetSetting;
    };
    u8 raw[128];
}
SaveOptions;

extern Save gSave;
extern SaveOptions gSaveOptions;
extern s8 gSaveFileNum;

#define gOotSave        (gSave.oot)
#define gMmSave         (gSave.mm)
#define gCustomSave     (gSave.custom)

u32  SaveRaw_Checksum(void);
int  SaveRaw_Read(void);
int  SaveRaw_ReadFrom(int id);
void SaveRaw_Write(void);
void SaveRaw_WriteTo(int id);
void SaveRaw_OptionsRead(void);
void SaveRaw_OptionsWrite(void);

struct PlayState;
void Game_PrepareSave(struct PlayState* play, int flags);
void Game_Save(struct PlayState* play, int flags);

#endif
