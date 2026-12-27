// Rdr_SkinConstruct (common/game/rdr/src/rdr_skin.c, 628 bytes): 0 of 157 instructions differ, but only with `(((s64 *) pWithinUpk)[1] << 32) >> 32` for a member that is a u32
// The original loads count twice, for the test (18B100, line 141) and again for the size of the list (18B114, line 150). With `->count == 0` in the test 26 differ, because the
// compiler makes one load serve both. The form below gives the second load, but nobody would have written it. `volatile` gives all instructions, too, and is no better.
// Tried: about 90 forms: other types and pointers, the order of the statements, bit fields, unions, other nesting.

/*
================
Rdr_SkinConstruct

Prepares a body after loading: loads its textures, and makes the list of the places in its packet where the tex0 of each has to go
================
*/
void Rdr_SkinConstruct(sRdrVUSkin *pSkin, char *resName)
{
    sDmaTag *pDmaTag;
    sVifCode *pVifCode;
    char fixName[128];
    sRdrNameList *pNameList;
    s32 lp;
    s32 count;
    s32 vifSize;
    u8 *pWithinUpk;
    sGfxTexture *pTex;

    Mat33_SetIdentity(&pSkin->mat);

    pSkin->pTri = (u128 *) ((u8 *) pSkin + ((sizeof(sRdrVUSkin) + 15) & ~15));

    strcpy(fixName, resName);
    Req_RepExt(fixName, "fix");
    pNameList = Res_Load(fixName, NULL, "Texture Name List");

    pSkin->ppTex = Mem_Malloc(pNameList->numUsed * sizeof(sGfxTexture *), "sRdrVUSkin");
    pSkin->numTex = pNameList->numUsed;

    pSkin->texNumPages = 0;

    for (lp = 0; lp < pNameList->numUsed; lp++) {
        pSkin->ppTex[lp] = Res_Load(pNameList->aNameStr[lp], NULL, "sGfxTexture");
        Gfx_TexConstruct(pSkin->ppTex[lp]);
        pSkin->texNumPages += pSkin->ppTex[lp]->texNumPages;
    }

    pSkin->pFixList = Mem_Malloc(pSkin->fixListSize * sizeof(sRdrTexFix), "sRdrTexFix");
    lp = 0;
    pDmaTag = (sDmaTag *) pSkin->pTri;

    while (1) {
        pVifCode = pDmaTag->vif;
        pWithinUpk = (u8 *) pVifCode;

        while (pVifCode < (sVifCode *) (pDmaTag + pDmaTag->qwc + 1)) {
            pWithinUpk += 8;

            if (pVifCode[1].cmd == VIF_UNPACK_V4_32) {
                vifSize = pVifCode[1].num;
                if (vifSize == 0) {
                    vifSize = 256;
                }
                vifSize *= 16;

                pVifCode = (sVifCode *) ((u8 *) pVifCode + (vifSize + 8));

                count = 0;
                while (count - vifSize <= 0) {
                    if ((((s64 *) pWithinUpk)[1] << 32) >> 32 == 0) {
                        break;
                    }

                    pTex = pSkin->ppTex[((sRdrVUSkinTriList *) pWithinUpk)->texTag];

                    pSkin->pFixList[lp].pFixup = (u64 *) pWithinUpk;
                    pSkin->pFixList[lp].pTex = pTex;
                    lp++;

                    count += sizeof(sRdrVUSkinTriList) + ((sRdrVUSkinTriList *) pWithinUpk)->count * sizeof(sRdrVUSkinTri);
                    pWithinUpk += sizeof(sRdrVUSkinTriList) + ((sRdrVUSkinTriList *) pWithinUpk)->count * sizeof(sRdrVUSkinTri);
                }
            } else {
                break;
            }
        }

        if (pDmaTag->id != DMA_RET) {
            pDmaTag = pDmaTag + pDmaTag->qwc + 1;
        } else {
            break;
        }
    }

    Mem_Free(pNameList);
}
