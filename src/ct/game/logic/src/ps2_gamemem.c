// ps2_gamemem.c -- where the game's files lie in memory, and how large the largest of each kind is

#include "common.h"

unsigned int gCSBRAM_SIZE = 0x2C0000;
void *gpPolData = NULL;
void *gpTexData = NULL;
void *gpColData = NULL;
void *gpObjData = NULL;
void *gpSplData = NULL;
void *gpMotData = NULL;
void *gpShadowData = NULL;
void *gpBlockData = NULL;
void *gpMPEGData = NULL;
void *gpMPEGPlayback = NULL;
void *gpComm = NULL;
void *gpCLang = NULL;
void *gpMenu = NULL;
void *gpMLang = NULL;
void *gpIcon = NULL;
void *gpLegalScreen = NULL;
sGfxTexture *gpLandmark = NULL;
void *gpSprGameRam = NULL;
void *gpSprLangRam = NULL;
unsigned int gPolLoaded = 0;
unsigned int gTexLoaded = 0;
unsigned int gColLoaded = 0;
unsigned int gObjLoaded = 0;
unsigned int gSplLoaded = 0;
unsigned int gSprComLoaded = 0;
unsigned int gSprMenuLoaded = 0;
u32 SHAD_DATA_LEN;
u32 POL_DATA_LEN;
u32 TEX_DATA_LEN;
u32 COL_DATA_LEN;
u32 OBJ_DATA_LEN;
u32 SPL_DATA_LEN;
u32 MOT_DATA_LEN;
u32 SPRGAME_SIZE;
u32 SPRLANG_SIZE;
u32 SPRMENU_SIZE;
u32 SPRMLANG_SIZE;
u32 SPRCOMM_SIZE;
u32 SPRCLANG_SIZE;
u32 MPEG_SIZE;
CLOAD_BHEAP *gCourseLoadBlockHdr;
u32 *gSizes;

/*
================
Ps2_GameMemInit

Reads the sizes of the game's files from a list on the disc, and gets the table of the memory blocks that the course is loaded into.
================
*/
void Ps2_GameMemInit(void)
{
    u32 *pSize;                                             // our name

    gSizes = Res_Load("main\\sizes.dat", NULL, "gSizes");

    pSize = gSizes;
    pSize++;                                                // the first number isn't used

    SHAD_DATA_LEN = *pSize++;
    POL_DATA_LEN = *pSize++;
    TEX_DATA_LEN = *pSize++;
    COL_DATA_LEN = *pSize++;
    OBJ_DATA_LEN = *pSize++;
    SPL_DATA_LEN = *pSize++;
    MOT_DATA_LEN = *pSize++;

    SPRGAME_SIZE = *pSize++;
    SPRLANG_SIZE = *pSize++;
    SPRMENU_SIZE = *pSize++;
    SPRMLANG_SIZE = *pSize++;

    SPRCOMM_SIZE = *pSize++;
    SPRCLANG_SIZE = *pSize++;

    MPEG_SIZE = *pSize++;

    // an entry for each 8 KB of the memory that the course shares with the pictures
    gCourseLoadBlockHdr = Mem_Malloc(((0x2C0000 + SPRGAME_SIZE + SPRLANG_SIZE) / 8192 + 1) * sizeof(CLOAD_BHEAP), "gCourseLoadBlockHdr");
}
