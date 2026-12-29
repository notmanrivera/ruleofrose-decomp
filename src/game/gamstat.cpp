#include "include_asm.h"
#include "game/gamstat.h"

extern "C" int gamIsTouching(GamMan *self, unsigned int oid)
{
    if (gamExists(self, oid) == 0) {
        return 0;
    }
    ACHRstat *obj = self->getACHRstat(oid);
    SctCell *unk114 = obj->m_secta;
    if (obj->m_flg & 0x80) {
        return 0;
    }
    u_long128 pos;
    objGetPos(obj, (float *)&pos);
    u_long128 *dst = (u_long128 *)self->m_probePos;
    do {
        register u_long128 copyVec PS2_REG("$6") = pos;
        *dst = copyVec;
    } while (0);
    register int zero PS2_REG("$6") = 0;
    self->m_statRadius = gamGetRadius(self, oid, zero);
    self->m_statCbRaw = g_gamStatDefaultCb;
    return gamCheckSolids(self, unk114, oid, 0, 0);
}

extern "C" int gamFindPcHit(GamMan *self, const u_long128 *probeVec, GamStatOut *outHit)
{
    ACHRstat *pcStat = self->m_pc;
    if (pcStat->m_flg & 0x80) {
        return 0;
    }
    SctCell *secta = gamFindSector(self, (float *)probeVec, pcStat->m_secta, 0);
    {
        register u_long128 *dst PS2_REG("$2") = (u_long128 *)self->m_probePos;
        do {
            register u_long128 copyVec PS2_REG("$6") = *probeVec;
            *dst = copyVec;
        } while (0);
    }
    register int zero PS2_REG("$6") = 0;
    self->m_statRadius = gamGetRadius(self, self->m_pcOid, zero);
    self->m_statCbRaw = g_gamStatDefaultCb;
    int found = gamCheckSolids(self, secta, self->m_pcOid, outHit, self->m_dogOid);
    if (found != 0 && outHit != 0) {
        unsigned int oid = outHit->m_oid;
        switch ((oid >> 23) & 0x1F) {
        case 1:
            found = 0;
            break;
        case 2: {
            ACHRstat *chr = self->getACHRstat(oid);
            outHit->m_oid = self->m_pcOid;
            if (chr != 0) {
                int *slot = &chr->m_avoidTaskID;
                if (taskIsAlive(&g_gamTaskMan, *slot) == 0) {
                    TskAvoidMove *obj = new TskAvoidMove(oid, outHit, 8, 0x1E, 0, 0);
                    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, obj, 0, slot, 0x11);
                }
            }
            break;
        }
        }
    }
    return found;
}

extern "C" int gamSetupDogProbe(GamMan *self, float *probeVec, float fparg0)
{
    register float *probePos PS2_REG("$16") = probeVec;
    register GamMan *gam PS2_REG("$17") = self;
    ACHRstat *dogStat = gam->m_dog;
    if (dogStat == 0 || (dogStat->m_flg & 0x80)) {
        return 0;
    }
    gamFindSector(gam, probePos, dogStat->m_secta, 0);
    do {
        register u_long128 *dst1 PS2_REG("$2") = (u_long128 *)gam->m_probePos;
        register u_long128 copyVec1 PS2_REG("$6") = *(u_long128 *)probePos;
        *dst1 = copyVec1;
    } while (0);
    probePos[0] += sinf(fparg0) * gam->m_hitRange[2];
    float cosAngle = cosf(fparg0);
    do {
        register float scale PS2_REG("$f2") = gam->m_hitRange[2];
        register float height PS2_REG("$f1");
        register u_long128 *dst2 PS2_REG("$2");
        do {
            height = probePos[2];
            dst2 = (u_long128 *)gam->m_probePosAlt;
        } while (0);
        probePos[2] = height + cosAngle * scale;
        register u_long128 copyVec2 PS2_REG("$6") = *(u_long128 *)probePos;
        *dst2 = copyVec2;
    } while (0);
    register int hitFound PS2_REG("$2");
    register const GamStatCallback *source PS2_REG("$7");
    {
        register float statRad PS2_REG("$f1");
        register float probeRad PS2_REG("$f0");
        do {
            statRad = gam->m_hitRange[0];
            source = &g_gamHitObjectSideCb;
            probeRad = gam->m_hitRange[1];
        } while (0);
        hitFound = 0;
        gam->m_statRadius = statRad;
        gam->m_probeRadius = probeRad;
    }
    gam->m_statCbRaw = *source;
    return hitFound;
}

extern "C" int gamFindHit(GamMan *self, const u_long128 *probeVec, unsigned int casterOid, unsigned int ignoreOid, int arg4, GamStatOut *outHit)
{
    GamStatOut localHit;
    int found;

    (void)arg4;
    if (gamCheckObjFlag(self, casterOid, 0x80) != 0) {
        return 0;
    }

    {
        register u_long128 *dst PS2_REG("$2") = (u_long128 *)self->m_probePos;
        do {
            register u_long128 copyVec PS2_REG("$6") = *probeVec;
            *dst = copyVec;
        } while (0);
    }

    register GamMan *ctx PS2_REG("$4") = self;
    self->m_statRadius = (casterOid != 0) ? gamGetRadius(ctx, casterOid, 0) : 25.0f;
    self->m_statCbRaw = g_gamStatDefaultCb;

    found = gamCheckSolids(self, 0, casterOid, &localHit, ignoreOid);
    if (outHit != 0 && found != 0) {
        *outHit = localHit;
        {
            unsigned int oid = outHit->m_oid;
            if (((oid >> 23) & 0x1F) == 2) {
                ACHRstat *chr = self->getACHRstat(oid);
                outHit->m_oid = casterOid;
                int *slot = &chr->m_avoidTaskID;
                if (taskIsAlive(&g_gamTaskMan, *slot) == 0) {
                    TskAvoidMove *obj = new TskAvoidMove(oid, outHit, 8, 0x1E, 0, 0);
                    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, obj, 0, slot, 0x11);
                }
            }
        }
    }
    return found;
}

extern "C" void gamAddSolid(GamMan *self, int solidType, unsigned int oid)
{
    GamList<GamStatElem>::iterator it;
    GamList<GamStatElem>::iterator last;
    GamStatElem elem;
    GamList<GamStatElem> *list = self->m_statList;

    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_oid == oid) {
            it = list->erase(it);
            break;
        }
        ++it;
    }
    if (!(it != last)) {
        it = self->m_statList->begin();
    }
    elem.m_unk04 = solidType;
    elem.m_oid = oid;
    self->m_statList->push_back(elem);
}

extern "C" void gamRemoveSolid(GamMan *self, unsigned int oid)
{
    GamList<GamStatElem>::iterator it;
    GamList<GamStatElem>::iterator last;
    GamList<GamStatElem> *list = self->m_statList;
    if (list->size() != 0) {
        it = list->begin();
        last = list->end();
        while (it != last) {
            if ((*it).m_oid == oid) {
                list->erase(it);
                return;
            }
            ++it;
        }
    }
}

extern "C" void gamClearSolids(GamMan *self, int clearKind)
{
    GamList<GamStatElem>::iterator it;
    GamList<GamStatElem>::iterator last;
    if (self->m_statList->size() != 0 && clearKind >= 0) {
        switch (clearKind) {
        case 3:
            it = self->m_statList->begin();
            last = self->m_statList->end();
            while (it != last) {
                if (((*it).m_oid >> 30) == 3) {
                    it = self->m_statList->erase(it);
                } else {
                    ++it;
                }
            }
            break;
        case 0:
        case 1:
        case 2:
            if (self->m_statList->size() != 0) {
                self->m_statList->clear();
            }
            break;
        }
    }
}

extern "C" int gamMakeSave(GamMan *self, void *theBuf)
{
    unsigned char *cursor = (unsigned char *)theBuf;
    unsigned char *start = cursor;
    unsigned char *base;
    int cnt;
    ((GamSaveHeader *)cursor)->m_magic[0] = 'F';
    ((GamSaveHeader *)cursor)->m_magic[1] = 'E';
    ((GamSaveHeader *)cursor)->m_magic[2] = 'B';
    ((GamSaveHeader *)cursor)->m_magic[3] = '_';
    ((GamSaveHeader *)cursor)->m_magic[4] = 'S';
    ((GamSaveHeader *)cursor)->m_magic[5] = 'A';
    ((GamSaveHeader *)cursor)->m_magic[6] = 'V';
    ((GamSaveHeader *)cursor)->m_magic[7] = 'E';
    ((GamSaveHeader *)cursor)->m_chapter = self->m_chapter;
    ((GamSaveHeader *)cursor)->m_inuMode = self->m_inuMode;
    ((GamSaveHeader *)cursor)->m_playTime = gamGetPlayTime(self);
    ((GamSaveHeader *)cursor)->m_unk18 = 0x2D10;
    ((GamSaveHeader *)cursor)->m_pcEquipItem = self->m_pcEquipItem;
    ((GamSaveHeader *)cursor)->m_findTargetItem = self->m_findTargetItem;
    strCopyMax(((GamSaveHeader *)cursor)->m_ver, g_gameBuildRevStr, 8);
    ((GamSaveHeader *)cursor)->m_version = 0x10;

    if (self->m_sysFlg2 & 0x20000000) {
        g_magGameBits->m_sysBits |= 0x8000;
    }

    cursor += 0x40;
    {
        int workVal = self->m_chapter;
        ((GamSysWork *)g_scrMan.m_varBufA)->m_chapter = workVal;
    }
    {
        int workVal = self->m_mapNo;
        ((GamSysWork *)g_scrMan.m_varBufA)->m_saveMapNo = workVal;
    }
    {
        int workVal = self->m_stageNo;
        ((GamSysWork *)g_scrMan.m_varBufA)->m_saveStageNo = workVal;
    }

    cursor += scrSaveVarsA(&g_scrMan, cursor);
    cursor += scrSaveVarsB(&g_scrMan, cursor);
    cursor += 8;
    cursor += objSave(self->m_pc, (ObjStatSave *)cursor);
    cursor += objSave(self->m_dog, (ObjStatSave *)cursor);

    {
        GamList<GamItemStock>::iterator sit;
        GamList<GamItemStock>::iterator send;
        GamSaveItem item;
        for (int i = 0; i < 12; i++) {
            item.m_uid = self->m_itemHave[i].m_uid;
            item.m_num = self->m_itemHave[i].m_num;
            memcpy(cursor, &item, sizeof(item));
            cursor += sizeof(item);
        }

        base = cursor;
        *(int *)base = self->m_itemStock.size();
        sit = self->m_itemStock.begin();
        send = self->m_itemStock.end();
        cursor = base + 8;
        int stockCount = 0;
        while (sit != send && stockCount++ < 0x14E) {
            item.m_uid = (*sit).m_item.m_uid;
            item.m_num = (*sit).m_item.m_num;
            memcpy(cursor, &item, sizeof(item));
            cursor += sizeof(item);
            ++sit;
        }
        base[0x53C] = 0x4E;
        cursor = base + 0x54C;
    }

    memcpy(cursor, self->m_removed, 0x5A4);
    cursor += 0x5A4;

    base = cursor;
    GamSaveDoor door;
    {
        DOOR_OBJ *doorPtr = self->m_doorObj;
        for (cnt = 0; cnt < self->m_doorObjHead->m_doorCount; cnt++, doorPtr++) {
            door.m_oid = (unsigned short)doorPtr->m_oid;
            door.m_doorBits = (unsigned short)doorPtr->m_flg;
            door.m_state = (unsigned short)doorPtr->m_state;
            memcpy(cursor, &door, sizeof(door));
            cursor += sizeof(door);
        }
        door.m_oid = 0;
        door.m_doorBits = 0;
        memcpy(cursor, &door, sizeof(door));
    }
    cursor = base + 0x3C8;

    base = cursor;
    {
        GamList<ObjStat *>::iterator vit;
        GamList<ObjStat *>::iterator vend;
        GamSaveCreatedFchr vfchr1;
        vit = self->m_vfchrList.begin();
        vend = self->m_vfchrList.end();
        cnt = 0;
        while (vit != vend && cnt < 0x26) {
            vfchr1.m_oid = (*vit)->getOID();
            if ((vfchr1.m_oid >> 30) == 1) {
                cnt++;
                vfchr1.m_uid = (*vit)->getUID();
                vfchr1.m_flg = (short)(*vit)->getFlg();
                fchrGetValue(*vit, 8, &vfchr1.m_area);
                fchrGetValue(*vit, 0x1000, &vfchr1.m_modelNo);
                fchrGetValue(*vit, 0x43, vfchr1.m_pos);
                memcpy(cursor, &vfchr1, sizeof(vfchr1));
                cursor += sizeof(vfchr1);
            }
            ++vit;
        }
        vfchr1.m_oid = 0;
        vfchr1.m_flg = 0;
        memcpy(cursor, &vfchr1, sizeof(vfchr1));
    }
    cursor = base + 0x4C0;

    base = cursor;
    {
        GamList<ObjStat *>::iterator vit;
        GamList<ObjStat *>::iterator vend;
        GamSaveFieldFchr vfchr2;
        vit = self->m_vfchrList.begin();
        vend = self->m_vfchrList.end();
        while (vit != vend) {
            vfchr2.m_oid = (*vit)->getOID();
            vfchr2.m_flg = (*vit)->getFlg();
            memcpy(cursor, &vfchr2, sizeof(vfchr2));
            cursor += sizeof(vfchr2);
            ++vit;
        }
        vfchr2.m_oid = 0;
        vfchr2.m_flg = 0;
        memcpy(cursor, &vfchr2, sizeof(vfchr2));
    }

    cursor = base + 0xC00;
    memcpy(cursor, &self->m_optSndOutput, 0x30);
    cursor += 0x30;

    GamSndMan *snd = self->getGamSnd();
    GamSndBgm *bgm = (snd->m_currentBgm >= 0) ? &snd->m_bgmSlots[snd->m_currentBgm] : &snd->m_bgmSlots[4];
    memcpy(cursor, bgm, sizeof(GamSndBgm));
    cursor += sizeof(GamSndBgm);

    GamUnqItem *unq = unqGetRecord((GamUnqMan *)self->m_unq, 0xA00);
    for (cnt = 0; cnt < 0x1C7; cnt++, unq++) {
        *cursor++ = (unsigned char)(unq->m_flg & 0xD5);
    }

    cursor += 0x39;
    return (int)(cursor - start);
}

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", g_gamStatDefaultCb);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", g_gamHitObjectSideCb);

static inline GamItem *itemAt_68A0(GamItem *base, int idx)
{
    return base + idx;
}

extern "C" int gamReadSave(GamMan *self, void *inBuf)
{
    char *cursor = (char *)inBuf;
    GamSaveHeader *hdr = (GamSaveHeader *)cursor;
    char *start = cursor;
    if (hdr->m_version < 7) {
        return 0;
    }

    self->m_chapter = hdr->m_chapter;
    self->m_inuMode = hdr->m_inuMode;
    self->m_playTime = hdr->m_playTime;
    self->m_pcEquipItem = (unsigned short)hdr->m_pcEquipItem;
    self->m_findTargetItem = (unsigned short)hdr->m_findTargetItem;
    self->m_sysFlg2 |= 0x200000;
    cursor += sizeof(GamSaveHeader);

    cursor += scrLoadVarsA(&g_scrMan, cursor);
    cursor += scrLoadVarsB(&g_scrMan, cursor);
    cursor += 8;

    self->m_chapter = -1;
    self->m_mapNo = -1;
    self->m_stageNo = -1;

    memcpy(self->m_pcSave, cursor, 0xB0);
    cursor += objLoad(self->m_pc, (const ObjStatSave *)cursor);

    memcpy(self->m_dogSave, cursor, 0xB0);
    cursor += objLoad(self->m_dog, (const ObjStatSave *)cursor);

    self->m_sysFlg2 |= 0x40;
    self->m_pc->getPosParam(self->m_pcPosSave);
    self->m_dog->getPosParam(self->m_dogPosSave);

    float rot[4];
    self->m_pc->getRotParam(rot);
    if ((double)rot[1] < -3.14159265358979323846 || (double)rot[1] > 3.14159265358979323846) {
        rot[1] = 0.0f;
    }
    self->m_pcPosSave[3] = rot[1];
    self->m_dog->getRotParam(rot);
    self->m_dogPosSave[3] = rot[1];

    gamClearItems(self);
    for (int i = 0; i < 12; i++) {
        GamItemStock readTmp;
        GamSaveItem *saveItem = (GamSaveItem *)cursor;
        readTmp.m_item.m_uid = saveItem->m_uid;
        readTmp.m_item.m_num = saveItem->m_num;
        readTmp.m_item.m_unq = (int)unqGetRecord((GamUnqMan *)self->m_unq, saveItem->m_uid);
        cursor += sizeof(GamSaveItem);
        *itemAt_68A0(self->m_itemHave.m_begin, i) = readTmp.m_item;
    }

    char *base = cursor;
    int stockNum = *(int *)cursor;
    cursor += 8;
    if (hdr->m_version < 0xD) {
        base = 0;
    }
    self->m_itemStock.clearUsed();
    for (int i = 0; i < stockNum; i++) {
        GamItemStock readTmp;
        GamSaveItem *saveItem = (GamSaveItem *)cursor;
        readTmp.m_item.m_uid = saveItem->m_uid;
        readTmp.m_item.m_num = saveItem->m_num;
        readTmp.m_item.m_unq = (int)unqGetRecord((GamUnqMan *)self->m_unq, saveItem->m_uid);
        cursor += sizeof(GamSaveItem);
        self->m_itemStock.push_back(readTmp);
    }

    if (hdr->m_version >= 0xF) {
        cursor = base + 0x538;
    } else if (hdr->m_version >= 0xD) {
        cursor = base + 0x4B0;
    }

    if (hdr->m_version >= 0x10) {
        self->m_removedMax = 0x169;
        cursor += 0x14;
    } else if (hdr->m_version >= 0xF) {
        self->m_removedMax = 0x14E;
        cursor += 0x14;
    } else {
        self->m_removedMax = *cursor;
        cursor += 0x10;
    }

    if (hdr->m_version >= 0x10) {
        memcpy(self->m_removed, cursor, 0x5A4);
        cursor += 0x5A4;
    } else if (hdr->m_version >= 0xF) {
        memcpy(self->m_removed, cursor, 0x538);
        cursor += 0x538;
    } else if (hdr->m_version >= 0xB) {
        memcpy(self->m_removed, cursor, 0x500);
        cursor += 0x500;
    } else {
        memcpy(self->m_removed, cursor, 0x200);
        cursor += 0x200;
    }

    // The 0x169 ints of m_removed: the game's loop has no body.
    for (int i = 0; i < 0x169; i++) {
    }

    if (hdr->m_version >= 0xD) {
        memcpy(self->m_savedDoors, cursor, 0x3C0);
        cursor += 0x3C0;
    } else if (hdr->m_version >= 0xC) {
        memcpy(self->m_savedDoors, cursor, 0x280);
        cursor += 0x280;
    } else {
        memcpy(self->m_savedDoors, cursor, 0x600);
        cursor += 0x600;
    }

    gamDropPlacedObjects(self, 0);
    cursor += 8;
    int i;
    if (hdr->m_version >= 0xA) {
        int vfMax = 0x26;
        if (hdr->m_version < 0x10) {
            vfMax = 0x2A;
            if (hdr->m_version < 0xF) {
                vfMax = (hdr->m_version >= 0xC) ? 0x30 : 0x40;
            }
        }
        base = cursor;
        for (i = 0; i < vfMax; i++) {
            GamSaveCreatedFchr *vfchrEntry = (GamSaveCreatedFchr *)cursor;
            if (vfchrEntry->m_oid == 0) {
                break;
            }
            gamMakePlacedObject(self, -1, vfchrEntry->m_oid, vfchrEntry->m_area, vfchrEntry->m_uid, vfchrEntry->m_pos);
            int readTmp = -1;
            ObjStat *obj = gamGetVFchr(self, vfchrEntry->m_oid);
            if (vfchrEntry->m_flg & 4) {
                obj->setFlg(4);
            } else {
                obj->unsetFlg(4);
            }
            if (vfchrEntry->m_flg & 1) {
                obj->setFlg(1);
            } else {
                obj->unsetFlg(1);
            }
            if (vfchrEntry->m_flg & 0x40) {
                obj->setFlg(0x40);
            } else {
                obj->unsetFlg(0x40);
            }
            if (vfchrEntry->m_flg & 0x80) {
                obj->setFlg(0x80);
            } else {
                obj->unsetFlg(0x80);
            }
            fchrSetValue((FCHRstat *)obj, 3, &readTmp);
            fchrSetValue((FCHRstat *)obj, 0x1000, &vfchrEntry->m_modelNo);
            fchrSetValue((FCHRstat *)obj, 0x43, vfchrEntry->m_pos);
            if (unqCheckFlag((GamUnqMan *)self->m_unq, vfchrEntry->m_uid, 0x200000) != 0) {
                obj->setFlg(1);
            }
            cursor += sizeof(GamSaveCreatedFchr);
        }
        cursor = base + vfMax * sizeof(GamSaveCreatedFchr);
    }

    memcpy(self->m_savedObjs, cursor, 0xC00);
    cursor += 0xC00;

    if (!(self->m_sysFlg2 & 0x400)) {
        memcpy(&self->m_optSndOutput, cursor, 0x30);
    }
    cursor += 0x30;

    memcpy(&self->m_savedBgm, cursor, 0x24);
    cursor += 0x24;

    if (((MagGameFlags *)g_scrMan.m_varBufB)->m_words[8] & 0x1000) {
        scrClearVars(&g_scrMan);
        gamClearItems(self);
        self->m_itemStock.clearUsed();
        ((MagGameFlags *)g_scrMan.m_varBufB)->m_words[0] |= 0x80000000;
        ((GamSysWork *)g_scrMan.m_varBufA)->m_chapter = 1;
        ((MagGameFlags *)g_scrMan.m_varBufB)->m_words[0] &= ~0x8000;
        memset(self->m_removed, 0, 0x5A4);
        self->m_playTime = 0;
        self->m_sysFlg2 &= ~0x40;
        GamUnqItem *unq = unqGetRecord((GamUnqMan *)self->m_unq, 0xA00);
        for (i = 0; i < 0x1C7; i++) {
            unq->m_flg &= ~0xD5;
            cursor++;
            unq++;
        }
        cursor += 0x39;
    } else {
        GamUnqItem *unq = unqGetRecord((GamUnqMan *)self->m_unq, 0xA00);
        for (i = 0; i < 0x1C7; i++) {
            unq->m_flg &= ~0xD5;
            unq->m_flg |= *cursor++;
            unq++;
        }
        cursor += 0x39;
        unsigned int *flagsPtr = &((MagGameFlags *)g_scrMan.m_varBufB)->m_words[7];
        *flagsPtr |= 0x80000000;
    }

    int one = 1;
    int unk7C = ((GamSysWork *)g_scrMan.m_varBufA)->m_sceneStage;
    if ((((MagGameFlags *)g_scrMan.m_varBufB)->m_words[0] & 0x8000) && unk7C != one && unk7C != 5 && unk7C != 7) {
        self->m_sysFlg2 |= 0x10000000;
        ((MagGameFlags *)g_scrMan.m_varBufB)->m_words[0] &= ~0x8000;
        self->m_pcCostume = ((GamSysWork *)g_scrMan.m_varBufA)->m_pcCostume;
        self->m_pcCostume2 = ((GamSysWork *)g_scrMan.m_varBufA)->m_pcCostume2;
    }

    return cursor - start;
}

extern "C" void func_001D7B00(void)
{
}

extern "C" int gamGetSectorIdIn(GamMan *self, unsigned int oid, int layerIdx)
{
    float pos[4];
    SctCell *out[4];

    switch ((oid >> 28) & 3) {
    case 1: {
        ACHRstat *obj = self->getACHRstat(oid);
        if (((oid >> 23) & 0x1F) == 0) {
            objUpdateSector(self->m_pc);
        }
        objGetPos(obj, pos);
        break;
    }
    case 2:
        fchrGetPos(self->getObjStat(oid), pos);
        break;
    }

    sctMapFindCells(g_magSystem.m_scene.getSctMap(), pos, out, 0, 40.0f, 0.0f);
    SctCell **cellPtr = &out[layerIdx];
    if (*cellPtr == 0) {
        return -1;
    }
    gamSetSectorLayer(self, 0);
    return (*cellPtr)->m_id;
}

extern "C" int gamCheckSolids(GamMan *self, void *arg1, unsigned int casterOid, GamStatOut *outHit, unsigned int ignoreOid)
{
    GamList<GamStatElem>::iterator it;
    GamList<GamStatElem>::iterator last;
    GamList<GamStatElem> *list = self->m_statList;

    (void)arg1;
    it = list->begin();
    last = list->end();
    if (list->size() != 0) {
        g_gamCheckSolidsCount = 0;
        while (it != last) {
            if (g_gamCheckSolidsCount++ >= 0x401) {
                return 0;
            }
            unsigned int solidOid = (*it).m_oid;
            if (solidOid != casterOid && (ignoreOid == 0 || solidOid != ignoreOid)) {
                if (((solidOid >> 23) & 0x1F) != 1 || g_magSystem.getBwnState() != 0xD) {
                    if ((self->*self->m_statCb)((*it).m_oid, outHit) != 0) {
                        return 1;
                    }
                }
            }
            ++it;
        }
    }
    return 0;
}

extern "C" float gamGetGroundYAt(GamMan *self, float *pos)
{
    SctCell *cells[4];
    sctMapFindCells(g_magSystem.m_scene.getSctMap(), pos, cells, 0, 40.0f, 0.0f);
    int i = self->m_sectorLayer;
    SctCell *cell = cells[i];
    if (cell == 0) {
        for (i = 0; i < 4; i++) {
            if (cells[i] != 0) {
                break;
            }
        }
        if (i == 4) {
            return 0.0f;
        }
        cell = cells[i];
    }
    return gamGetGroundY(self, cell, pos, i);
}

extern "C" void gamUseSectorLayer(GamMan *self, int layer)
{
    gamSetSectorLayer(self, layer);
}

extern "C" SctCell *gamGetSector(GamMan *self, int cellIdx, int layer)
{
    gamSetSectorLayer(self, layer);
    return g_magSystem.m_scene.m_sctMap.m_layers[layer].getCell(cellIdx);
}

extern "C" SctCell *gamFindSectorAt(GamMan *self, float *pos, int layer)
{
    SctCell *cells[4];
    gamSetSectorLayer(self, layer);
    sctMapFindCells(g_magSystem.m_scene.getSctMap(), pos, cells, 0, 40.0f, 0.0f);
    return cells[layer];
}

extern "C" SctCell *gamFindNextSector(GamMan *self, float *pos, int *cellIdxPtr, int layer)
{
    gamSetSectorLayer(self, layer);
    SctLayer *entry = &g_magSystem.m_scene.m_sctMap.m_layers[layer];
    int idx = sctLayerFindNeighbor(entry, *cellIdxPtr, pos, 40.0f);
    if (idx == -1) {
        return 0;
    }
    return entry->getCell(idx);
}

extern "C" SctCell *gamFindSector(GamMan *self, float *pos, SctCell *hintCell, int layer)
{
    SctCell *cells[4];
    gamSetSectorLayer(self, layer);
    memset(cells, 0, sizeof(cells));
    cells[layer] = hintCell;
    sctMapFindCells(g_magSystem.m_scene.getSctMap(), pos, cells, hintCell != 0, 200.0f, 0.0f);
    if (cells[layer] != 0 && (cells[layer]->m_flags & 4) != 0) {
        return 0;
    }
    return cells[layer];
}

extern "C" void func_001D8114(void)
{
}

extern "C" SctCell *gamGetSectorCenter(GamMan *arg0, int cellIdx, float *outCenter, int layer)
{
    (void)arg0;
    SctLayer *entry = &g_magSystem.m_scene.m_sctMap.m_layers[layer];
    register SctCell *cell PS2_REG("$4") = entry->getCell(cellIdx);
    outCenter[0] = cell->m_center[0];
    outCenter[1] = cell->m_center[1];
    outCenter[2] = cell->m_center[2];
    return cell;
}

extern "C" float gamGetGroundY(GamMan *arg0, SctCell *cell, float *pos, int layer)
{
    (void)arg0;
    float groundY = 100000.0f;
    if (cell != 0) {
        groundY = sctLayerGetHeight(0.0f, &g_magSystem.m_scene.m_sctMap.m_layers[layer], cell->m_id, pos);
    }
    return groundY;
}

extern "C" int gamGetPathLength(GamMan *self, int startCell, int endCell, int arg3, int arg4, int arg5, int layer)
{
    SctCellPath stack;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    return gamFindPath(self, layer, startCell, endCell, &stack);
}

static inline int sctSearchPath(SctMap *map, SctPathReq *req)
{
    return sctLayerSearchPath(&map->m_layers[req->m_index], req);
}

// The cell theCell of the map's layer theLayer, or 0 if that layer is empty.
static inline SctCell *mapCell(SctMap *theMap, int theLayer, int theCell)
{
    SctLayer *layer = &theMap->m_layers[theLayer];
    if (layer->m_layer == 0) {
        return 0;
    }
    if (layer->m_cells == 0) {
        return 0;
    }
    return &layer->m_cells[theCell];
}

// Finds a path between two cells of a layer; the number of cells in it.
extern "C" int gamFindPath(GamMan *self, int theLayer, int theStart, int theEnd, SctCellPath *thePath)
{
    SctPathReq req;
    SctCell *start[4];
    SctCell *end[4];
    int pathLen;

    memset(start, 0, sizeof(start));
    memset(end, 0, sizeof(end));

    start[theLayer] = mapCell(&g_gamSctMap, theLayer, theStart);
    end[theLayer] = mapCell(&g_gamSctMap, theLayer, theEnd);
    req.m_startCells = start;
    req.m_endCells = end;
    req.m_index = theLayer;
    req.m_outPath = thePath;
    pathLen = sctSearchPath(&g_gamSctMap, &req);
    if (pathLen != 0) {
        pathLen = thePath->m_num;
    }
    return pathLen;
}

extern "C" int func_001D831C()
{
    return 0;
}

extern "C" int func_001D8324()
{
    return 0;
}

extern "C" int func_001D832C()
{
    return 0;
}

extern "C" int func_001D8334()
{
    return 0;
}

extern "C" int func_001D833C()
{
    return 0;
}

extern "C" int func_001D8344()
{
    return 0;
}

extern "C" int func_001D834C()
{
    return 0;
}

extern "C" void func_001D8354(void)
{
}

extern "C" void func_001D835C(void)
{
}

extern "C" int func_001D8364()
{
    return 0;
}

extern "C" int gamGetSectorFlags(GamMan *self, int cellIdx)
{
    SctCell *cell = g_magSystem.m_scene.m_sctMap.m_layers[self->m_sectorLayer].getCell(cellIdx);
    return cell->m_flags;
}

extern "C" void gamSetSectorLayer(GamMan *self, int layer)
{
    self->m_sectorLayer = layer;
}

extern "C" int gamLookUpItem(GamMan *arg0, int colIdx, int lookupVal, int outColIdx)
{
    (void)arg0;
    int foundVal = -1;
    switch (colIdx) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
        for (int i = 0; g_gamStatLookup[i][colIdx] != -1; i++) {
            if (lookupVal == g_gamStatLookup[i][colIdx]) {
                foundVal = g_gamStatLookup[i][outColIdx];
                break;
            }
        }
        break;
    case 5:
        break;
    case 0x63:
        foundVal = g_gamStatLookup[lookupVal][outColIdx];
        break;
    }
    return foundVal;
}

extern "C" int func_001D84A8(GamMan *)
{
    return 1;
}

extern "C" int func_001D84B0(GamMan *)
{
    return 0;
}

extern "C" int func_001D84B8()
{
    return 0;
}

extern "C" int func_001D84C0()
{
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", g_gamStatLookup);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC3D8);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC3E8);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC3F8);

extern "C" void valueTableAlloc(GamValueTable *self, int defaultVal, int count)
{
    int size = count * 2;
    self->m_keys = (unsigned short *)g_bedMemory.alloc(size, "game/gamstat.cpp", 0x1F, 0, 2);
    self->m_vals = (unsigned short *)g_bedMemory.alloc(size, "game/gamstat.cpp", 0x21, 0, 2);
    memset(self->m_keys, 0, size);
    memset(self->m_vals, 0, size);
    self->m_defaultVal = defaultVal;
    self->m_count = count;
    self->m_unk14 = 0;
    self->m_unk10 = 0;
}

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", g_objOidGetterSlot);
