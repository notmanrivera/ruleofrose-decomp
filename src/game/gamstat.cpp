#include "include_asm.h"
#include "game/gamstat.h"

extern "C" int gamIsTouching(GamMan *arg0, unsigned int arg1)
{
    if (gamExists(arg0, arg1) == 0) {
        return 0;
    }
    ACHRstat *obj = arg0->getACHRstat(arg1);
    SctCell *unk114 = obj->m_secta;
    if (obj->m_flg & 0x80) {
        return 0;
    }
    u_long128 pos;
    objGetPos(obj, (float *)&pos);
    u_long128 *dst = (u_long128 *)arg0->m_probePos;
    do {
        register u_long128 tmp PS2_REG("$6") = pos;
        *dst = tmp;
    } while (0);
    register int zero PS2_REG("$6") = 0;
    arg0->m_statRadius = gamGetRadius(arg0, arg1, zero);
    arg0->m_statCbRaw = g_gamStatDefaultCb;
    return gamCheckSolids(arg0, unk114, arg1, 0, 0);
}

extern "C" int gamFindPcHit(GamMan *arg0, const u_long128 *arg1, GamStatOut *arg2)
{
    ACHRstat *pc = arg0->m_pc;
    if (pc->m_flg & 0x80) {
        return 0;
    }
    SctCell *secta = gamFindSector(arg0, (float *)arg1, pc->m_secta, 0);
    {
        register u_long128 *dst PS2_REG("$2") = (u_long128 *)arg0->m_probePos;
        do {
            register u_long128 tmp PS2_REG("$6") = *arg1;
            *dst = tmp;
        } while (0);
    }
    register int zero PS2_REG("$6") = 0;
    arg0->m_statRadius = gamGetRadius(arg0, arg0->m_pcOid, zero);
    arg0->m_statCbRaw = g_gamStatDefaultCb;
    int ret = gamCheckSolids(arg0, secta, arg0->m_pcOid, arg2, arg0->m_dogOid);
    if (ret != 0 && arg2 != 0) {
        unsigned int oid = arg2->m_oid;
        switch ((oid >> 23) & 0x1F) {
        case 1:
            ret = 0;
            break;
        case 2: {
            ACHRstat *chr = arg0->getACHRstat(oid);
            arg2->m_oid = arg0->m_pcOid;
            if (chr != 0) {
                int *slot = &chr->m_avoidTaskID;
                if (taskIsAlive(&g_gamTaskMan, *slot) == 0) {
                    TskAvoidMove *obj = new TskAvoidMove(oid, arg2, 8, 0x1E, 0, 0);
                    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, obj, 0, slot, 0x11);
                }
            }
            break;
        }
        }
    }
    return ret;
}

extern "C" int func_001D58D8(GamMan *arg0, float *arg1, float fparg0)
{
    register float *p1 PS2_REG("$16") = arg1;
    register GamMan *p0 PS2_REG("$17") = arg0;
    ACHRstat *temp_v1 = p0->m_dog;
    if (temp_v1 == 0 || (temp_v1->m_flg & 0x80)) {
        return 0;
    }
    gamFindSector(p0, p1, temp_v1->m_secta, 0);
    do {
        register u_long128 *dst1 PS2_REG("$2") = (u_long128 *)p0->m_probePos;
        register u_long128 tmp1 PS2_REG("$6") = *(u_long128 *)p1;
        *dst1 = tmp1;
    } while (0);
    p1[0] += sinf(fparg0) * p0->m_hitRange[2];
    float cosAngle = cosf(fparg0);
    do {
        register float scale PS2_REG("$f2") = p0->m_hitRange[2];
        register float height PS2_REG("$f1");
        register u_long128 *dst2 PS2_REG("$2");
        do {
            height = p1[2];
            dst2 = (u_long128 *)p0->m_probePosAlt;
        } while (0);
        p1[2] = height + cosAngle * scale;
        register u_long128 tmp2 PS2_REG("$6") = *(u_long128 *)p1;
        *dst2 = tmp2;
    } while (0);
    register int result PS2_REG("$2");
    register const GamCb225D0 *source PS2_REG("$7");
    {
        register float f1 PS2_REG("$f1");
        register float f0 PS2_REG("$f0");
        do {
            f1 = p0->m_hitRange[0];
            source = &g_gamHitObjectSideCb;
            f0 = p0->m_hitRange[1];
        } while (0);
        result = 0;
        p0->m_statRadius = f1;
        p0->m_probeRadius = f0;
    }
    p0->m_statCbRaw = *source;
    return result;
}

extern "C" int gamFindHit(GamMan *arg0, const u_long128 *arg1, unsigned int arg2, unsigned int arg3, int arg4, GamStatOut *arg5)
{
    GamStatOut sp10;
    int ret;

    (void)arg4;
    if (gamCheckObjFlag(arg0, arg2, 0x80) != 0) {
        return 0;
    }

    {
        register u_long128 *dst PS2_REG("$2") = (u_long128 *)arg0->m_probePos;
        do {
            register u_long128 tmp PS2_REG("$6") = *arg1;
            *dst = tmp;
        } while (0);
    }

    register GamMan *ctx PS2_REG("$4") = arg0;
    arg0->m_statRadius = (arg2 != 0) ? gamGetRadius(ctx, arg2, 0) : 25.0f;
    arg0->m_statCbRaw = g_gamStatDefaultCb;

    ret = gamCheckSolids(arg0, 0, arg2, &sp10, arg3);
    if (arg5 != 0 && ret != 0) {
        *arg5 = sp10;
        {
            unsigned int oid = arg5->m_oid;
            if (((oid >> 23) & 0x1F) == 2) {
                ACHRstat *chr = arg0->getACHRstat(oid);
                arg5->m_oid = arg2;
                int *slot = &chr->m_avoidTaskID;
                if (taskIsAlive(&g_gamTaskMan, *slot) == 0) {
                    TskAvoidMove *obj = new TskAvoidMove(oid, arg5, 8, 0x1E, 0, 0);
                    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, obj, 0, slot, 0x11);
                }
            }
        }
    }
    return ret;
}

extern "C" void gamAddSolid(GamMan *arg0, int arg1, unsigned int arg2)
{
    GamList<GamStatElem>::iterator it;
    GamList<GamStatElem>::iterator last;
    GamStatElem elem;
    GamList<GamStatElem> *list = arg0->m_statList;

    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_oid == arg2) {
            it = list->erase(it);
            break;
        }
        ++it;
    }
    if (!(it != last)) {
        it = arg0->m_statList->begin();
    }
    elem.m_unk04 = arg1;
    elem.m_oid = arg2;
    arg0->m_statList->push_back(elem);
}

extern "C" void gamRemoveSolid(GamMan *arg0, unsigned int arg1)
{
    GamList<GamStatElem>::iterator it;
    GamList<GamStatElem>::iterator last;
    GamList<GamStatElem> *list = arg0->m_statList;
    if (list->size() != 0) {
        it = list->begin();
        last = list->end();
        while (it != last) {
            if ((*it).m_oid == arg1) {
                list->erase(it);
                return;
            }
            ++it;
        }
    }
}

extern "C" void gamClearSolids(GamMan *arg0, int arg1)
{
    GamList<GamStatElem>::iterator it;
    GamList<GamStatElem>::iterator last;
    if (arg0->m_statList->size() != 0 && arg1 >= 0) {
        switch (arg1) {
        case 3:
            it = arg0->m_statList->begin();
            last = arg0->m_statList->end();
            while (it != last) {
                if (((*it).m_oid >> 30) == 3) {
                    it = arg0->m_statList->erase(it);
                } else {
                    ++it;
                }
            }
            break;
        case 0:
        case 1:
        case 2:
            if (arg0->m_statList->size() != 0) {
                arg0->m_statList->clear();
            }
            break;
        }
    }
}

extern "C" int gamMakeSave(GamMan *arg0, void *theBuf)
{
    unsigned char *p = (unsigned char *)theBuf;
    unsigned char *start = p;
    unsigned char *base;
    int cnt;
    ((GamSaveHeader *)p)->m_magic[0] = 'F';
    ((GamSaveHeader *)p)->m_magic[1] = 'E';
    ((GamSaveHeader *)p)->m_magic[2] = 'B';
    ((GamSaveHeader *)p)->m_magic[3] = '_';
    ((GamSaveHeader *)p)->m_magic[4] = 'S';
    ((GamSaveHeader *)p)->m_magic[5] = 'A';
    ((GamSaveHeader *)p)->m_magic[6] = 'V';
    ((GamSaveHeader *)p)->m_magic[7] = 'E';
    ((GamSaveHeader *)p)->m_chapter = arg0->m_chapter;
    ((GamSaveHeader *)p)->m_inuMode = arg0->m_inuMode;
    ((GamSaveHeader *)p)->m_playTime = gamGetPlayTime(arg0);
    ((GamSaveHeader *)p)->m_unk18 = 0x2D10;
    ((GamSaveHeader *)p)->m_pcEquipItem = arg0->m_pcEquipItem;
    ((GamSaveHeader *)p)->m_findTargetItem = arg0->m_findTargetItem;
    strCopyMax(((GamSaveHeader *)p)->m_ver, g_gameBuildRevStr, 8);
    ((GamSaveHeader *)p)->m_version = 0x10;

    if (arg0->m_sysFlg2 & 0x20000000) {
        g_magGameBits->m_sysBits |= 0x8000;
    }

    p += 0x40;
    {
        int v = arg0->m_chapter;
        ((GamSysWork *)g_scrMan.m_varBufA)->m_chapter = v;
    }
    {
        int v = arg0->m_mapNo;
        ((GamSysWork *)g_scrMan.m_varBufA)->m_unkC4 = v;
    }
    {
        int v = arg0->m_stageNo;
        ((GamSysWork *)g_scrMan.m_varBufA)->m_unkC8 = v;
    }

    p += scrSaveVarsA(&g_scrMan, p);
    p += scrSaveVarsB(&g_scrMan, p);
    p += 8;
    p += objSave(arg0->m_pc, (ObjStatSave *)p);
    p += objSave(arg0->m_dog, (ObjStatSave *)p);

    {
        GamList<GamItemStock>::iterator sit;
        GamList<GamItemStock>::iterator send;
        GamSaveItem item;
        for (int i = 0; i < 12; i++) {
            item.m_uid = arg0->m_itemHave[i].m_uid;
            item.m_num = arg0->m_itemHave[i].m_num;
            memcpy(p, &item, sizeof(item));
            p += sizeof(item);
        }

        base = p;
        *(int *)base = arg0->m_itemStock.size();
        sit = arg0->m_itemStock.begin();
        send = arg0->m_itemStock.end();
        p = base + 8;
        int n = 0;
        while (sit != send && n++ < 0x14E) {
            item.m_uid = (*sit).m_item.m_uid;
            item.m_num = (*sit).m_item.m_num;
            memcpy(p, &item, sizeof(item));
            p += sizeof(item);
            ++sit;
        }
        base[0x53C] = 0x4E;
        p = base + 0x54C;
    }

    memcpy(p, arg0->m_removed, 0x5A4);
    p += 0x5A4;

    base = p;
    GamSaveDoor door;
    {
        DOOR_OBJ *d = arg0->m_doorObj;
        for (cnt = 0; cnt < arg0->m_doorObjHead->m_doorCount; cnt++, d++) {
            door.m_oid = (unsigned short)d->m_oid;
            door.m_doorBits = (unsigned short)d->m_flg;
            door.m_state = (unsigned short)d->m_state;
            memcpy(p, &door, sizeof(door));
            p += sizeof(door);
        }
        door.m_oid = 0;
        door.m_doorBits = 0;
        memcpy(p, &door, sizeof(door));
    }
    p = base + 0x3C8;

    base = p;
    {
        GamList<ObjStat *>::iterator vit;
        GamList<ObjStat *>::iterator vend;
        GamSaveVFchr1 vf1;
        vit = arg0->m_vfchrList.begin();
        vend = arg0->m_vfchrList.end();
        cnt = 0;
        while (vit != vend && cnt < 0x26) {
            vf1.m_oid = (*vit)->getOID();
            if ((vf1.m_oid >> 30) == 1) {
                cnt++;
                vf1.m_uid = (*vit)->getUID();
                vf1.m_flg = (short)(*vit)->getFlg();
                fchrGetValue(*vit, 8, &vf1.m_area);
                fchrGetValue(*vit, 0x1000, &vf1.m_modelNo);
                fchrGetValue(*vit, 0x43, vf1.m_pos);
                memcpy(p, &vf1, sizeof(vf1));
                p += sizeof(vf1);
            }
            ++vit;
        }
        vf1.m_oid = 0;
        vf1.m_flg = 0;
        memcpy(p, &vf1, sizeof(vf1));
    }
    p = base + 0x4C0;

    base = p;
    {
        GamList<ObjStat *>::iterator vit;
        GamList<ObjStat *>::iterator vend;
        GamSaveVFchr2 vf2;
        vit = arg0->m_vfchrList.begin();
        vend = arg0->m_vfchrList.end();
        while (vit != vend) {
            vf2.m_oid = (*vit)->getOID();
            vf2.m_flg = (*vit)->getFlg();
            memcpy(p, &vf2, sizeof(vf2));
            p += sizeof(vf2);
            ++vit;
        }
        vf2.m_oid = 0;
        vf2.m_flg = 0;
        memcpy(p, &vf2, sizeof(vf2));
    }

    p = base + 0xC00;
    memcpy(p, &arg0->m_optSndOutput, 0x30);
    p += 0x30;

    GamSndMan *snd = arg0->getGamSnd();
    GamSndBgm *bgm = (snd->m_currentBgm >= 0) ? &snd->m_bgmSlots[snd->m_currentBgm] : &snd->m_bgmSlots[4];
    memcpy(p, bgm, sizeof(GamSndBgm));
    p += sizeof(GamSndBgm);

    GamUnq200 *unq = unqGetRecord((GamUnqMan *)arg0->m_unq, 0xA00);
    for (cnt = 0; cnt < 0x1C7; cnt++, unq++) {
        *p++ = (unsigned char)(unq->m_flg & 0xD5);
    }

    p += 0x39;
    return (int)(p - start);
}

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", g_gamStatDefaultCb);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", g_gamHitObjectSideCb);

static inline GamItem *itemAt_68A0(GamItem *base, int idx)
{
    return base + idx;
}

extern "C" int gamReadSave(GamMan *arg0, void *arg1)
{
    char *p = (char *)arg1;
    GamSaveHeader *hdr = (GamSaveHeader *)p;
    char *start = p;
    if (hdr->m_version < 7) {
        return 0;
    }

    arg0->m_chapter = hdr->m_chapter;
    arg0->m_inuMode = hdr->m_inuMode;
    arg0->m_playTime = hdr->m_playTime;
    arg0->m_pcEquipItem = (unsigned short)hdr->m_pcEquipItem;
    arg0->m_findTargetItem = (unsigned short)hdr->m_findTargetItem;
    arg0->m_sysFlg2 |= 0x200000;
    p += sizeof(GamSaveHeader);

    p += scrLoadVarsA(&g_scrMan, p);
    p += scrLoadVarsB(&g_scrMan, p);
    p += 8;

    arg0->m_chapter = -1;
    arg0->m_mapNo = -1;
    arg0->m_stageNo = -1;

    memcpy(arg0->m_pcSave, p, 0xB0);
    p += objLoad(arg0->m_pc, (const ObjStatSave *)p);

    memcpy(arg0->m_dogSave, p, 0xB0);
    p += objLoad(arg0->m_dog, (const ObjStatSave *)p);

    arg0->m_sysFlg2 |= 0x40;
    arg0->m_pc->getPosParam(arg0->m_pcPosSave);
    arg0->m_dog->getPosParam(arg0->m_dogPosSave);

    float rot[4];
    arg0->m_pc->getRotParam(rot);
    if ((double)rot[1] < -3.14159265358979323846 || (double)rot[1] > 3.14159265358979323846) {
        rot[1] = 0.0f;
    }
    arg0->m_pcPosSave[3] = rot[1];
    arg0->m_dog->getRotParam(rot);
    arg0->m_dogPosSave[3] = rot[1];

    gamClearItems(arg0);
    for (int i = 0; i < 12; i++) {
        GamItemStock tmp;
        GamSaveItem *si = (GamSaveItem *)p;
        tmp.m_item.m_uid = si->m_uid;
        tmp.m_item.m_num = si->m_num;
        tmp.m_item.m_unq = (int)unqGetRecord((GamUnqMan *)arg0->m_unq, si->m_uid);
        p += sizeof(GamSaveItem);
        *itemAt_68A0(arg0->m_itemHave.m_begin, i) = tmp.m_item;
    }

    char *base = p;
    int stockNum = *(int *)p;
    p += 8;
    if (hdr->m_version < 0xD) {
        base = 0;
    }
    arg0->m_itemStock.clearUsed();
    for (int i = 0; i < stockNum; i++) {
        GamItemStock tmp;
        GamSaveItem *si = (GamSaveItem *)p;
        tmp.m_item.m_uid = si->m_uid;
        tmp.m_item.m_num = si->m_num;
        tmp.m_item.m_unq = (int)unqGetRecord((GamUnqMan *)arg0->m_unq, si->m_uid);
        p += sizeof(GamSaveItem);
        arg0->m_itemStock.push_back(tmp);
    }

    if (hdr->m_version >= 0xF) {
        p = base + 0x538;
    } else if (hdr->m_version >= 0xD) {
        p = base + 0x4B0;
    }

    if (hdr->m_version >= 0x10) {
        arg0->m_removedMax = 0x169;
        p += 0x14;
    } else if (hdr->m_version >= 0xF) {
        arg0->m_removedMax = 0x14E;
        p += 0x14;
    } else {
        arg0->m_removedMax = *p;
        p += 0x10;
    }

    if (hdr->m_version >= 0x10) {
        memcpy(arg0->m_removed, p, 0x5A4);
        p += 0x5A4;
    } else if (hdr->m_version >= 0xF) {
        memcpy(arg0->m_removed, p, 0x538);
        p += 0x538;
    } else if (hdr->m_version >= 0xB) {
        memcpy(arg0->m_removed, p, 0x500);
        p += 0x500;
    } else {
        memcpy(arg0->m_removed, p, 0x200);
        p += 0x200;
    }

    // The 0x169 ints of m_removed: the game's loop has no body.
    for (int i = 0; i < 0x169; i++) {
    }

    if (hdr->m_version >= 0xD) {
        memcpy(arg0->m_savedDoors, p, 0x3C0);
        p += 0x3C0;
    } else if (hdr->m_version >= 0xC) {
        memcpy(arg0->m_savedDoors, p, 0x280);
        p += 0x280;
    } else {
        memcpy(arg0->m_savedDoors, p, 0x600);
        p += 0x600;
    }

    gamDropPlacedObjects(arg0, 0);
    p += 8;
    int i;
    if (hdr->m_version >= 0xA) {
        int vfMax = 0x26;
        if (hdr->m_version < 0x10) {
            vfMax = 0x2A;
            if (hdr->m_version < 0xF) {
                vfMax = (hdr->m_version >= 0xC) ? 0x30 : 0x40;
            }
        }
        base = p;
        for (i = 0; i < vfMax; i++) {
            GamSaveVFchr1 *vf = (GamSaveVFchr1 *)p;
            if (vf->m_oid == 0) {
                break;
            }
            gamMakePlacedObject(arg0, -1, vf->m_oid, vf->m_area, vf->m_uid, vf->m_pos);
            int tmp = -1;
            ObjStat *obj = gamGetVFchr(arg0, vf->m_oid);
            if (vf->m_flg & 4) {
                obj->setFlg(4);
            } else {
                obj->unsetFlg(4);
            }
            if (vf->m_flg & 1) {
                obj->setFlg(1);
            } else {
                obj->unsetFlg(1);
            }
            if (vf->m_flg & 0x40) {
                obj->setFlg(0x40);
            } else {
                obj->unsetFlg(0x40);
            }
            if (vf->m_flg & 0x80) {
                obj->setFlg(0x80);
            } else {
                obj->unsetFlg(0x80);
            }
            fchrSetValue((FCHRstat *)obj, 3, &tmp);
            fchrSetValue((FCHRstat *)obj, 0x1000, &vf->m_modelNo);
            fchrSetValue((FCHRstat *)obj, 0x43, vf->m_pos);
            if (unqCheckFlag((GamUnqMan *)arg0->m_unq, vf->m_uid, 0x200000) != 0) {
                obj->setFlg(1);
            }
            p += sizeof(GamSaveVFchr1);
        }
        p = base + vfMax * sizeof(GamSaveVFchr1);
    }

    memcpy(arg0->m_savedObjs, p, 0xC00);
    p += 0xC00;

    if (!(arg0->m_sysFlg2 & 0x400)) {
        memcpy(&arg0->m_optSndOutput, p, 0x30);
    }
    p += 0x30;

    memcpy(&arg0->m_savedBgm, p, 0x24);
    p += 0x24;

    if (((MagGameFlags *)g_scrMan.m_varBufB)->m_words[8] & 0x1000) {
        scrClearVars(&g_scrMan);
        gamClearItems(arg0);
        arg0->m_itemStock.clearUsed();
        ((MagGameFlags *)g_scrMan.m_varBufB)->m_words[0] |= 0x80000000;
        ((GamSysWork *)g_scrMan.m_varBufA)->m_chapter = 1;
        ((MagGameFlags *)g_scrMan.m_varBufB)->m_words[0] &= ~0x8000;
        memset(arg0->m_removed, 0, 0x5A4);
        arg0->m_playTime = 0;
        arg0->m_sysFlg2 &= ~0x40;
        GamUnq200 *unq = unqGetRecord((GamUnqMan *)arg0->m_unq, 0xA00);
        for (i = 0; i < 0x1C7; i++) {
            unq->m_flg &= ~0xD5;
            p++;
            unq++;
        }
        p += 0x39;
    } else {
        GamUnq200 *unq = unqGetRecord((GamUnqMan *)arg0->m_unq, 0xA00);
        for (i = 0; i < 0x1C7; i++) {
            unq->m_flg &= ~0xD5;
            unq->m_flg |= *p++;
            unq++;
        }
        p += 0x39;
        unsigned int *f = &((MagGameFlags *)g_scrMan.m_varBufB)->m_words[7];
        *f |= 0x80000000;
    }

    int one = 1;
    int unk7C = ((GamSysWork *)g_scrMan.m_varBufA)->m_sceneStage;
    if ((((MagGameFlags *)g_scrMan.m_varBufB)->m_words[0] & 0x8000) && unk7C != one && unk7C != 5 && unk7C != 7) {
        arg0->m_sysFlg2 |= 0x10000000;
        ((MagGameFlags *)g_scrMan.m_varBufB)->m_words[0] &= ~0x8000;
        arg0->m_pcCostume = ((GamSysWork *)g_scrMan.m_varBufA)->m_pcCostume;
        arg0->m_pcCostume2 = ((GamSysWork *)g_scrMan.m_varBufA)->m_pcCostume2;
    }

    return p - start;
}

extern "C" void func_001D7B00(void)
{
}

extern "C" int gamGetSectorIdIn(GamMan *arg0, unsigned int arg1, int arg2)
{
    float pos[4];
    SctCell *out[4];

    switch ((arg1 >> 28) & 3) {
    case 1: {
        ACHRstat *obj = arg0->getACHRstat(arg1);
        if (((arg1 >> 23) & 0x1F) == 0) {
            objUpdateSector(arg0->m_pc);
        }
        objGetPos(obj, pos);
        break;
    }
    case 2:
        fchrGetPos(arg0->getObjStat(arg1), pos);
        break;
    }

    sctMapFindCells(D_006FBD80.getSctMap(), pos, out, 0, 40.0f, 0.0f);
    SctCell **p = &out[arg2];
    if (*p == 0) {
        return -1;
    }
    gamSetSectorLayer(arg0, 0);
    return (*p)->m_id;
}

extern "C" int gamCheckSolids(GamMan *arg0, void *arg1, unsigned int arg2, GamStatOut *arg3, unsigned int arg4)
{
    GamList<GamStatElem>::iterator it;
    GamList<GamStatElem>::iterator last;
    GamList<GamStatElem> *list = arg0->m_statList;

    (void)arg1;
    it = list->begin();
    last = list->end();
    if (list->size() != 0) {
        g_gamCheckSolidsCount = 0;
        while (it != last) {
            if (g_gamCheckSolidsCount++ >= 0x401) {
                return 0;
            }
            unsigned int id = (*it).m_oid;
            if (id != arg2 && (arg4 == 0 || id != arg4)) {
                if (((id >> 23) & 0x1F) != 1 || g_magSystem.getBwnState() != 0xD) {
                    if ((arg0->*arg0->m_statCb)((*it).m_oid, arg3) != 0) {
                        return 1;
                    }
                }
            }
            ++it;
        }
    }
    return 0;
}

extern "C" float gamGetGroundYAt(GamMan *arg0, float *arg1)
{
    SctCell *sp[4];
    sctMapFindCells(D_006FBD80.getSctMap(), arg1, sp, 0, 40.0f, 0.0f);
    int i = arg0->m_sectorLayer;
    SctCell *p = sp[i];
    if (p == 0) {
        for (i = 0; i < 4; i++) {
            if (sp[i] != 0) {
                break;
            }
        }
        if (i == 4) {
            return 0.0f;
        }
        p = sp[i];
    }
    return gamGetGroundY(arg0, p, arg1, i);
}

extern "C" void gamUseSectorLayer(GamMan *arg0, int arg1)
{
    gamSetSectorLayer(arg0, arg1);
}

extern "C" SctCell *gamGetSector(GamMan *arg0, int arg1, int arg2)
{
    gamSetSectorLayer(arg0, arg2);
    return D_007811B4[arg2].getCell(arg1);
}

extern "C" SctCell *gamFindSectorAt(GamMan *arg0, float *arg1, int arg2)
{
    SctCell *sp[4];
    gamSetSectorLayer(arg0, arg2);
    sctMapFindCells(D_006FBD80.getSctMap(), arg1, sp, 0, 40.0f, 0.0f);
    return sp[arg2];
}

extern "C" SctCell *gamFindNextSector(GamMan *arg0, float *arg1, int *arg2, int arg3)
{
    gamSetSectorLayer(arg0, arg3);
    SctLayer *entry = &D_007811B4[arg3];
    int idx = sctLayerFindNeighbor(entry, *arg2, arg1, 40.0f);
    if (idx == -1) {
        return 0;
    }
    return entry->getCell(idx);
}

extern "C" SctCell *gamFindSector(GamMan *arg0, float *arg1, SctCell *arg2, int arg3)
{
    SctCell *sp[4];
    gamSetSectorLayer(arg0, arg3);
    memset(sp, 0, sizeof(sp));
    sp[arg3] = arg2;
    sctMapFindCells(D_006FBD80.getSctMap(), arg1, sp, arg2 != 0, 200.0f, 0.0f);
    if (sp[arg3] != 0 && (sp[arg3]->m_flags & 4) != 0) {
        return 0;
    }
    return sp[arg3];
}

extern "C" void func_001D8114(void)
{
}

extern "C" SctCell *gamGetSectorCenter(GamMan *arg0, int arg1, float *arg2, int arg3)
{
    (void)arg0;
    SctLayer *entry = &D_007811B4[arg3];
    register SctCell *ptr PS2_REG("$4") = entry->getCell(arg1);
    arg2[0] = ptr->m_center[0];
    arg2[1] = ptr->m_center[1];
    arg2[2] = ptr->m_center[2];
    return ptr;
}

extern "C" float gamGetGroundY(GamMan *arg0, SctCell *arg1, float *arg2, int arg3)
{
    (void)arg0;
    float ret = 100000.0f;
    if (arg1 != 0) {
        ret = sctLayerGetHeight(0.0f, &D_007811B4[arg3], arg1->m_id, arg2);
    }
    return ret;
}

extern "C" int gamGetPathLength(GamMan *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
{
    SctCellPath stack;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    return gamFindPath(arg0, arg6, arg1, arg2, &stack);
}

static inline int sctSearchPath(SctMap *map, SctPathReq *req)
{
    return sctLayerSearchPath(&map->m_layers[req->m_index], req);
}

// The cell theCell of the map's layer theLayer, or 0 if that layer is empty.
static inline SctCell *mapCell(SctMap *theMap, int theLayer, int theCell)
{
    SctLayer *l = &theMap->m_layers[theLayer];
    if (l->m_layer == 0) {
        return 0;
    }
    if (l->m_cells == 0) {
        return 0;
    }
    return &l->m_cells[theCell];
}

// Finds a path between two cells of a layer; the number of cells in it.
extern "C" int gamFindPath(GamMan *self, int theLayer, int theStart, int theEnd, SctCellPath *thePath)
{
    SctPathReq req;
    SctCell *start[4];
    SctCell *end[4];
    int ret;

    memset(start, 0, sizeof(start));
    memset(end, 0, sizeof(end));

    start[theLayer] = mapCell(&D_007811AC, theLayer, theStart);
    end[theLayer] = mapCell(&D_007811AC, theLayer, theEnd);
    req.m_startCells = start;
    req.m_endCells = end;
    req.m_index = theLayer;
    req.m_outPath = thePath;
    ret = sctSearchPath(&D_007811AC, &req);
    if (ret != 0) {
        ret = thePath->m_num;
    }
    return ret;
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

extern "C" int gamGetSectorFlags(GamMan *arg0, int arg1)
{
    SctCell *ptr = D_007811B4[arg0->m_sectorLayer].getCell(arg1);
    return ptr->m_flags;
}

extern "C" void gamSetSectorLayer(GamMan *arg0, int arg1)
{
    arg0->m_sectorLayer = arg1;
}

extern "C" int gamLookUpItem(GamMan *arg0, int arg1, int arg2, int arg3)
{
    (void)arg0;
    int ret = -1;
    switch (arg1) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
        for (int i = 0; g_gamStatLookup[i][arg1] != -1; i++) {
            if (arg2 == g_gamStatLookup[i][arg1]) {
                ret = g_gamStatLookup[i][arg3];
                break;
            }
        }
        break;
    case 5:
        break;
    case 0x63:
        ret = g_gamStatLookup[arg2][arg3];
        break;
    }
    return ret;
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

extern "C" void valueTableAlloc(GamTrg0 *arg0, int arg1, int arg2)
{
    int size = arg2 * 2;
    arg0->m_keys = (unsigned short *)g_bedMemory.alloc(size, "game/gamstat.cpp", 0x1F, 0, 2);
    arg0->m_vals = (unsigned short *)g_bedMemory.alloc(size, "game/gamstat.cpp", 0x21, 0, 2);
    memset(arg0->m_keys, 0, size);
    memset(arg0->m_vals, 0, size);
    arg0->m_defaultVal = arg1;
    arg0->m_count = arg2;
    arg0->m_unk14 = 0;
    arg0->m_unk10 = 0;
}

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", g_objOidGetterSlot);
