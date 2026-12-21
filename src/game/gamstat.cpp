#include "include_asm.h"
#include "game/gamstat.h"

extern "C" int func_001D5610(GamMan *arg0, unsigned int arg1)
{
    if (func_001D046C(arg0, arg1) == 0) {
        return 0;
    }
    ACHRstat *obj = arg0->getACHRstat(arg1);
    SctCell *unk114 = obj->m_secta;
    if (obj->m_flg & 0x80) {
        return 0;
    }
    u_long128 pos;
    func_001D890C(obj, (float *)&pos);
    u_long128 *dst = (u_long128 *)arg0->m_unk225B0;
    do {
        register u_long128 tmp PS2_REG("$6") = pos;
        *dst = tmp;
    } while (0);
    register int zero PS2_REG("$6") = 0;
    arg0->m_statRadius = func_001D4A3C(arg0, arg1, zero);
    arg0->m_statCbRaw = D_002FC1D8;
    return func_001D7C20(arg0, unk114, arg1, 0, 0);
}

extern "C" int func_001D56F4(GamMan *arg0, const u_long128 *arg1, GamStatOut *arg2)
{
    ACHRstat *pc = arg0->m_pc;
    if (pc->m_flg & 0x80) {
        return 0;
    }
    SctCell *secta = func_001D8064(arg0, (float *)arg1, pc->m_secta, 0);
    {
        register u_long128 *dst PS2_REG("$2") = (u_long128 *)arg0->m_unk225B0;
        do {
            register u_long128 tmp PS2_REG("$6") = *arg1;
            *dst = tmp;
        } while (0);
    }
    register int zero PS2_REG("$6") = 0;
    arg0->m_statRadius = func_001D4A3C(arg0, arg0->m_pcOid, zero);
    arg0->m_statCbRaw = D_002FC1D8;
    int ret = func_001D7C20(arg0, secta, arg0->m_pcOid, arg2, arg0->m_dogOid);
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
                int *slot = &chr->m_unk3E8;
                if (func_001E7D7C(&D_007A3D80, *slot) == 0) {
                    TskAvoidMove *obj = new TskAvoidMove(oid, arg2, 8, 0x1E, 0, 0);
                    func_001E71FC(&D_007A3D80, 1, -1, 1, 0, obj, 0, slot, 0x11);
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
    func_001D8064(p0, p1, temp_v1->m_secta, 0);
    do {
        register u_long128 *dst1 PS2_REG("$2") = (u_long128 *)p0->m_unk225B0;
        register u_long128 tmp1 PS2_REG("$6") = *(u_long128 *)p1;
        *dst1 = tmp1;
    } while (0);
    p1[0] += sinf(fparg0) * p0->m_unk21FBC[2];
    float cosAngle = cosf(fparg0);
    do {
        register float scale PS2_REG("$f2") = p0->m_unk21FBC[2];
        register float height PS2_REG("$f1");
        register u_long128 *dst2 PS2_REG("$2");
        do {
            height = p1[2];
            dst2 = (u_long128 *)p0->m_unk225C0;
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
            f1 = p0->m_unk21FBC[0];
            source = &D_002FC1E0;
            f0 = p0->m_unk21FBC[1];
        } while (0);
        result = 0;
        p0->m_statRadius = f1;
        p0->m_unk225A4 = f0;
    }
    p0->m_statCbRaw = *source;
    return result;
}

extern "C" int func_001D5A0C(GamMan *arg0, const u_long128 *arg1, unsigned int arg2, unsigned int arg3, int arg4, GamStatOut *arg5)
{
    GamStatOut sp10;
    int ret;

    (void)arg4;
    if (func_001D1720(arg0, arg2, 0x80) != 0) {
        return 0;
    }

    {
        register u_long128 *dst PS2_REG("$2") = (u_long128 *)arg0->m_unk225B0;
        do {
            register u_long128 tmp PS2_REG("$6") = *arg1;
            *dst = tmp;
        } while (0);
    }

    register GamMan *ctx PS2_REG("$4") = arg0;
    arg0->m_statRadius = (arg2 != 0) ? func_001D4A3C(ctx, arg2, 0) : 25.0f;
    arg0->m_statCbRaw = D_002FC1D8;

    ret = func_001D7C20(arg0, 0, arg2, &sp10, arg3);
    if (arg5 != 0 && ret != 0) {
        *arg5 = sp10;
        {
            unsigned int oid = arg5->m_oid;
            if (((oid >> 23) & 0x1F) == 2) {
                ACHRstat *chr = arg0->getACHRstat(oid);
                arg5->m_oid = arg2;
                int *slot = &chr->m_unk3E8;
                if (func_001E7D7C(&D_007A3D80, *slot) == 0) {
                    TskAvoidMove *obj = new TskAvoidMove(oid, arg5, 8, 0x1E, 0, 0);
                    func_001E71FC(&D_007A3D80, 1, -1, 1, 0, obj, 0, slot, 0x11);
                }
            }
        }
    }
    return ret;
}

extern "C" void func_001D5BC8(GamMan *arg0, int arg1, unsigned int arg2)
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

extern "C" void func_001D5DA0(GamMan *arg0, unsigned int arg1)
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

// NON_MATCHING: 23/109 differ, 36 edits (pure a1/a2 swap in GamList::erase)
#ifdef NON_MATCHING
extern "C" void func_001D5EC4(GamMan *arg0, int arg1)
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
#else
INCLUDE_ASM("asm/nonmatchings/game/gamstat", func_001D5EC4);
#endif

// NON_MATCHING: 443/522 differ, 239 edits (exact size 0x828, stack -0x110; arg1/start vs fp spill swap)
#ifdef NON_MATCHING
extern "C" int func_001D6078(GamMan *arg0, void *arg1)
{
    unsigned char *start = (unsigned char *)arg1;
    unsigned char *base;
    int cnt;
    GamSaveHeader *hdr = (GamSaveHeader *)arg1;
    hdr->m_magic[0] = 'F';
    hdr->m_magic[1] = 'E';
    hdr->m_magic[2] = 'B';
    hdr->m_magic[3] = '_';
    hdr->m_magic[4] = 'S';
    hdr->m_magic[5] = 'A';
    hdr->m_magic[6] = 'V';
    hdr->m_magic[7] = 'E';
    hdr->m_chapter = arg0->m_chapter;
    hdr->m_inuMode = arg0->m_inuMode;
    hdr->m_unk1C = func_001C6C98(arg0);
    hdr->m_unk18 = 0x2D10;
    hdr->m_pcEquipItem = arg0->m_pcEquipItem;
    hdr->m_findTargetItem = arg0->m_findTargetItem;
    func_0021838C(hdr->m_ver, D_002D9E18, 8);
    hdr->m_unk28 = 0x10;

    if (arg0->chkSysFlg2(0x20000000)) {
        D_007B2060->m_unk00 |= 0x8000;
    }

    arg1 = (unsigned char *)arg1 + 0x40;
    {
        int v = arg0->m_chapter;
        ((GamSysWork *)D_007A4440.m_varBufA)->m_chapter = v;
    }
    {
        int v = arg0->m_mapNo;
        ((GamSysWork *)D_007A4440.m_varBufA)->m_unkC4 = v;
    }
    {
        int v = arg0->m_unk21F80;
        ((GamSysWork *)D_007A4440.m_varBufA)->m_unkC8 = v;
    }

    arg1 = (unsigned char *)arg1 + func_00214E98(&D_007A4440, arg1);
    arg1 = (unsigned char *)arg1 + func_002150B0(&D_007A4440, arg1);
    arg1 = (unsigned char *)arg1 + 8;
    arg1 = (unsigned char *)arg1 + func_001D96EC(arg0->m_pc, (ObjStatSave *)arg1);
    arg1 = (unsigned char *)arg1 + func_001D96EC(arg0->m_dog, (ObjStatSave *)arg1);

    unsigned char *p = (unsigned char *)arg1;
    {
        GamList<GamItemStock>::iterator sit;
        GamList<GamItemStock>::iterator send;
        GamSaveItem item;
        for (int i = 0; i < 12; i++) {
            item.m_uid = arg0->m_itemHave.m_begin[i].m_uid;
            item.m_num = arg0->m_itemHave.m_begin[i].m_num;
            memcpy(p, &item, sizeof(item));
            p += sizeof(item);
        }

        base = p;
        *(int *)base = arg0->m_itemStock.size();
        sit = arg0->m_itemStock.begin();
        send = arg0->m_itemStock.end();
        p = base + 8;
        cnt = 0;
        while (sit != send && cnt < 0x14E) {
            item.m_uid = (*sit).m_item.m_uid;
            item.m_num = (*sit).m_item.m_num;
            memcpy(p, &item, sizeof(item));
            p += sizeof(item);
            ++sit;
            cnt++;
        }
        base[0x53C] = 0x4E;
        p = base + 0x54C;
    }

    memcpy(p, arg0->m_unk1F240, 0x5A4);
    p += 0x5A4;

    base = p;
    GamSaveDoor door;
    {
        DOOR_OBJ *d = arg0->m_doorObj;
        for (cnt = 0; cnt < arg0->m_doorObjHead->m_unk08; cnt++, d++) {
            door.m_unk00 = (unsigned short)d->m_unk00;
            door.m_unk02 = (unsigned short)d->m_unk04;
            door.m_unk04 = (unsigned short)d->m_unk0C;
            memcpy(p, &door, sizeof(door));
            p += sizeof(door);
        }
        door.m_unk00 = 0;
        door.m_unk02 = 0;
        memcpy(p, &door, sizeof(door));
    }
    p = base + 0x3C8;

    GamSaveVFchr1 vf1;
    base = p;
    {
        GamList<ObjStat *>::iterator vit;
        GamList<ObjStat *>::iterator vend;
        vit = arg0->m_vfchrList.begin();
        vend = arg0->m_vfchrList.end();
        cnt = 0;
        while (vit != vend && cnt < 0x26) {
            vf1.m_oid = (*vit)->getOID();
            if ((vf1.m_oid >> 30) == 1) {
                cnt++;
                vf1.m_uid = (*vit)->getUID();
                vf1.m_flg = (short)(*vit)->getFlg();
                func_001DB31C(*vit, 8, &vf1.m_area);
                func_001DB31C(*vit, 0x1000, &vf1.m_unk0C);
                func_001DB31C(*vit, 0x43, vf1.m_pos);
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
        vit = arg0->m_vfchrList.begin();
        vend = arg0->m_vfchrList.end();
        GamSaveVFchr2 vf2;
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

    GamUnq200 *unq = func_001DBFA0((GamUnqMan *)arg0->m_unq, 0xA00);
    for (cnt = 0; cnt < 0x1C7; cnt++) {
        *p++ = (unsigned char)(unq[cnt].m_flg & 0xD5);
    }

    return (int)((p + 0x39) - start);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamstat", func_001D6078);
#endif

// NON_MATCHING: 14/1176 differ, 1 reloc differs, 7 edits
#ifdef NON_MATCHING
static inline GamItem *itemAt_68A0(GamItem *base, int idx)
{
    return base + idx;
}

extern "C" int func_001D68A0(GamMan *arg0, void *arg1)
{
    char *p = (char *)arg1;
    GamSaveHeader *hdr = (GamSaveHeader *)p;
    char *start = p;
    if (hdr->m_unk28 < 7) {
        return 0;
    }

    arg0->m_chapter = hdr->m_chapter;
    arg0->m_inuMode = hdr->m_inuMode;
    arg0->m_playTime = hdr->m_unk1C;
    arg0->m_pcEquipItem = (unsigned short)hdr->m_pcEquipItem;
    arg0->m_findTargetItem = (unsigned short)hdr->m_findTargetItem;
    arg0->m_sysFlg2 |= 0x200000;
    p += sizeof(GamSaveHeader);

    p += func_002152B8(&D_007A4440, p);
    p += func_00215430(&D_007A4440, p);
    p += 8;

    arg0->m_chapter = -1;
    arg0->m_mapNo = -1;
    arg0->m_unk21F80 = -1;

    memcpy(arg0->m_pcSave, p, 0xB0);
    p += func_001D9830(arg0->m_pc, (const ObjStatSave *)p);

    memcpy(arg0->m_dogSave, p, 0xB0);
    p += func_001D9830(arg0->m_dog, (const ObjStatSave *)p);

    arg0->m_sysFlg2 |= 0x40;
    arg0->m_pc->getPosParam(arg0->m_pcPosSave);
    arg0->m_dog->getPosParam(arg0->m_dogPosSave);

    float rot[4];
    arg0->m_pc->getRotParam(rot);
    if ((double)rot[1] < -3.141592653589793 || (double)rot[1] > 3.141592653589793) {
        rot[1] = 0.0f;
    }
    arg0->m_pcPosSave[3] = rot[1];
    arg0->m_dog->getRotParam(rot);
    arg0->m_dogPosSave[3] = rot[1];

    func_001C845C(arg0);
    for (int i = 0; i < 12; i++) {
        GamItemStock tmp;
        GamSaveItem *si = (GamSaveItem *)p;
        tmp.m_item.m_uid = si->m_uid;
        tmp.m_item.m_num = si->m_num;
        tmp.m_item.m_unq = (int)func_001DBFA0((GamUnqMan *)arg0->m_unq, si->m_uid);
        p += sizeof(GamSaveItem);
        *itemAt_68A0(arg0->m_itemHave.m_begin, i) = tmp.m_item;
    }

    char *base = p;
    int stockNum = *(int *)p;
    p += 8;
    if (hdr->m_unk28 < 0xD) {
        base = 0;
    }
    arg0->m_itemStock.clearUsed();
    for (int i = 0; i < stockNum; i++) {
        GamItemStock tmp;
        GamSaveItem *si = (GamSaveItem *)p;
        tmp.m_item.m_uid = si->m_uid;
        tmp.m_item.m_num = si->m_num;
        tmp.m_item.m_unq = (int)func_001DBFA0((GamUnqMan *)arg0->m_unq, si->m_uid);
        p += sizeof(GamSaveItem);
        arg0->m_itemStock.push_back(tmp);
    }

    if (hdr->m_unk28 >= 0xF) {
        p = base + 0x538;
    } else if (hdr->m_unk28 >= 0xD) {
        p = base + 0x4B0;
    }

    if (hdr->m_unk28 >= 0x10) {
        arg0->m_unk1F244 = 0x169;
        p += 0x14;
    } else if (hdr->m_unk28 >= 0xF) {
        arg0->m_unk1F244 = 0x14E;
        p += 0x14;
    } else {
        arg0->m_unk1F244 = *p;
        p += 0x10;
    }

    if (hdr->m_unk28 >= 0x10) {
        memcpy(arg0->m_unk1F240, p, 0x5A4);
        p += 0x5A4;
    } else if (hdr->m_unk28 >= 0xF) {
        memcpy(arg0->m_unk1F240, p, 0x538);
        p += 0x538;
    } else if (hdr->m_unk28 >= 0xB) {
        memcpy(arg0->m_unk1F240, p, 0x500);
        p += 0x500;
    } else {
        memcpy(arg0->m_unk1F240, p, 0x200);
        p += 0x200;
    }

    for (int i = 0; i <= 0x167; i += 4) {
    }

    if (hdr->m_unk28 >= 0xD) {
        memcpy(arg0->m_unk18BC0, p, 0x3C0);
        p += 0x3C0;
    } else if (hdr->m_unk28 >= 0xC) {
        memcpy(arg0->m_unk18BC0, p, 0x280);
        p += 0x280;
    } else {
        memcpy(arg0->m_unk18BC0, p, 0x600);
        p += 0x600;
    }

    func_001CEA44(arg0, 0);
    p += 8;
    int i;
    if (hdr->m_unk28 >= 0xA) {
        int vfMax = 0x26;
        if (hdr->m_unk28 < 0x10) {
            vfMax = 0x2A;
            if (hdr->m_unk28 < 0xF) {
                vfMax = (hdr->m_unk28 >= 0xC) ? 0x30 : 0x40;
            }
        }
        base = p;
        for (i = 0; i < vfMax; i++) {
            GamSaveVFchr1 *vf = (GamSaveVFchr1 *)p;
            if (vf->m_oid == 0) {
                break;
            }
            func_001CC044(arg0, -1, vf->m_oid, vf->m_area, vf->m_uid, vf->m_pos);
            int tmp = -1;
            ObjStat *obj = func_001D2D00(arg0, vf->m_oid);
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
            func_001DB520((FCHRstat *)obj, 3, &tmp);
            func_001DB520((FCHRstat *)obj, 0x1000, &vf->m_unk0C);
            func_001DB520((FCHRstat *)obj, 0x43, vf->m_pos);
            if (func_001DD00C((GamUnqMan *)arg0->m_unq, vf->m_uid, 0x200000) != 0) {
                obj->setFlg(1);
            }
            p += sizeof(GamSaveVFchr1);
        }
        p = base + vfMax * sizeof(GamSaveVFchr1);
    }

    memcpy(arg0->m_unk18BC4, p, 0xC00);
    p += 0xC00;

    if (!(arg0->m_sysFlg2 & 0x400)) {
        memcpy(&arg0->m_optSndOutput, p, 0x30);
    }
    p += 0x30;

    memcpy(&arg0->m_unk22A5C, p, 0x24);
    p += 0x24;

    if (((MagGameFlags *)D_007A4440.m_varBufB)->m_words[8] & 0x1000) {
        func_0020F1A8(&D_007A4440);
        func_001C845C(arg0);
        arg0->m_itemStock.clearUsed();
        ((MagGameFlags *)D_007A4440.m_varBufB)->m_words[0] |= 0x80000000;
        ((GamSysWork *)D_007A4440.m_varBufA)->m_chapter = 1;
        ((MagGameFlags *)D_007A4440.m_varBufB)->m_words[0] &= ~0x8000;
        memset(arg0->m_unk1F240, 0, 0x5A4);
        arg0->m_playTime = 0;
        arg0->m_sysFlg2 &= ~0x40;
        GamUnq200 *unq = func_001DBFA0((GamUnqMan *)arg0->m_unq, 0xA00);
        for (i = 0; i < 0x1C7; i++) {
            unq->m_flg &= ~0xD5;
            p++;
            unq++;
        }
        p += 0x39;
    } else {
        GamUnq200 *unq = func_001DBFA0((GamUnqMan *)arg0->m_unq, 0xA00);
        for (i = 0; i < 0x1C7; i++) {
            unq->m_flg &= ~0xD5;
            unq->m_flg |= *p++;
            unq++;
        }
        p += 0x39;
        unsigned int *f = &((MagGameFlags *)D_007A4440.m_varBufB)->m_words[7];
        *f |= 0x80000000;
    }

    int unk7C = ((GamSysWork *)D_007A4440.m_varBufA)->m_unk7C;
    if ((((MagGameFlags *)D_007A4440.m_varBufB)->m_words[0] & 0x8000) && unk7C != 1 && unk7C != 5 && unk7C != 7) {
        arg0->m_sysFlg2 |= 0x10000000;
        ((MagGameFlags *)D_007A4440.m_varBufB)->m_words[0] &= ~0x8000;
        arg0->m_pcCostume = ((GamSysWork *)D_007A4440.m_varBufA)->m_pcCostume;
        arg0->m_pcCostume2 = ((GamSysWork *)D_007A4440.m_varBufA)->m_pcCostume2;
    }

    return p - start;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamstat", func_001D68A0);
#endif

extern "C" void func_001D7B00(void)
{
}

extern "C" int func_001D7B08(GamMan *arg0, unsigned int arg1, int arg2)
{
    float pos[4];
    SctCell *out[4];

    switch ((arg1 >> 28) & 3) {
    case 1: {
        ACHRstat *obj = arg0->getACHRstat(arg1);
        if (((arg1 >> 23) & 0x1F) == 0) {
            func_001D8DC4(arg0->m_pc);
        }
        func_001D890C(obj, pos);
        break;
    }
    case 2:
        func_001DB71C(arg0->getObjStat(arg1), pos);
        break;
    }

    func_0017C340(D_006FBD80.getSctMap(), pos, out, 0, 40.0f, 0.0f);
    SctCell **p = &out[arg2];
    if (*p == 0) {
        return -1;
    }
    func_001D83C0(arg0, 0);
    return (*p)->m_id;
}

extern "C" int func_001D7C20(GamMan *arg0, void *arg1, unsigned int arg2, GamStatOut *arg3, unsigned int arg4)
{
    GamList<GamStatElem>::iterator it;
    GamList<GamStatElem>::iterator last;
    GamList<GamStatElem> *list = arg0->m_statList;

    (void)arg1;
    it = list->begin();
    last = list->end();
    if (list->size() != 0) {
        D_002D8F58 = 0;
        while (it != last) {
            if (D_002D8F58++ >= 0x401) {
                return 0;
            }
            unsigned int id = (*it).m_oid;
            if (id != arg2 && (arg4 == 0 || id != arg4)) {
                if (((id >> 23) & 0x1F) != 1 || D_006E9840.func_00119090() != 0xD) {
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

extern "C" float func_001D7DE4(GamMan *arg0, float *arg1)
{
    SctCell *sp[4];
    func_0017C340(D_006FBD80.getSctMap(), arg1, sp, 0, 40.0f, 0.0f);
    int i = arg0->m_unk22AB0;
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
    return func_001D817C(arg0, p, arg1, i);
}

extern "C" void func_001D7EB8(GamMan *arg0, int arg1)
{
    func_001D83C0(arg0, arg1);
}

extern "C" SctCell *func_001D7ED4(GamMan *arg0, int arg1, int arg2)
{
    func_001D83C0(arg0, arg2);
    return D_007811B4[arg2].getCell(arg1);
}

extern "C" SctCell *func_001D7F48(GamMan *arg0, float *arg1, int arg2)
{
    SctCell *sp[4];
    func_001D83C0(arg0, arg2);
    func_0017C340(D_006FBD80.getSctMap(), arg1, sp, 0, 40.0f, 0.0f);
    return sp[arg2];
}

extern "C" SctCell *func_001D7FB8(GamMan *arg0, float *arg1, int *arg2, int arg3)
{
    func_001D83C0(arg0, arg3);
    SctLayer *entry = &D_007811B4[arg3];
    int idx = func_0017DED0(entry, *arg2, arg1, 40.0f);
    if (idx == -1) {
        return 0;
    }
    return entry->getCell(idx);
}

extern "C" SctCell *func_001D8064(GamMan *arg0, float *arg1, SctCell *arg2, int arg3)
{
    SctCell *sp[4];
    func_001D83C0(arg0, arg3);
    memset(sp, 0, sizeof(sp));
    sp[arg3] = arg2;
    func_0017C340(D_006FBD80.getSctMap(), arg1, sp, arg2 != 0, 200.0f, 0.0f);
    if (sp[arg3] != 0 && (sp[arg3]->m_flags & 4) != 0) {
        return 0;
    }
    return sp[arg3];
}

extern "C" void func_001D8114(void)
{
}

extern "C" SctCell *func_001D811C(GamMan *arg0, int arg1, float *arg2, int arg3)
{
    (void)arg0;
    SctLayer *entry = &D_007811B4[arg3];
    register SctCell *ptr PS2_REG("$4") = entry->getCell(arg1);
    arg2[0] = ptr->m_center[0];
    arg2[1] = ptr->m_center[1];
    arg2[2] = ptr->m_center[2];
    return ptr;
}

extern "C" float func_001D817C(GamMan *arg0, SctCell *arg1, float *arg2, int arg3)
{
    (void)arg0;
    float ret = 100000.0f;
    if (arg1 != 0) {
        ret = func_0017DD5C(0.0f, &D_007811B4[arg3], arg1->m_id, arg2);
    }
    return ret;
}

extern "C" int func_001D81C4(GamMan *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
{
    SctCellPath stack;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    return func_001D81F0(arg0, arg6, arg1, arg2, &stack);
}

// NON_MATCHING: 28/75 differ, 29 edits
#ifdef NON_MATCHING
static inline SctCell *getCell2_81F0(SctLayer *l, int i)
{
    if (l->m_layer == 0) {
        return 0;
    }
    if (l->m_cells == 0) {
        return 0;
    }
    return &l->m_cells[i];
}

extern "C" int func_001D81F0(GamMan *arg0, int arg1, int arg2, int arg3, SctCellPath *arg4)
{
    SctPathReq param;
    SctCell *sp10[4];
    SctCell *sp20[4];
    int ret;

    (void)arg0;
    memset(sp10, 0, sizeof(sp10));
    memset(sp20, 0, sizeof(sp20));

    SctMap *map = &D_007811AC;
    sp10[arg1] = getCell2_81F0(&D_007811B4[arg1], arg2);
    SctLayer *e2 = &map->m_layers[arg1];
    sp20[arg1] = getCell2_81F0(e2, arg3);

    param.m_startCells = sp10;
    param.m_endCells = sp20;
    param.m_index = arg1;
    param.m_outPath = arg4;

    ret = func_0017D298(e2, &param);
    if (ret != 0) {
        ret = arg4->m_num;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamstat", func_001D81F0);
#endif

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

extern "C" int func_001D836C(GamMan *arg0, int arg1)
{
    SctCell *ptr = D_007811B4[arg0->m_unk22AB0].getCell(arg1);
    return ptr->m_flags;
}

extern "C" void func_001D83C0(GamMan *arg0, int arg1)
{
    arg0->m_unk22AB0 = arg1;
}

extern "C" int func_001D83D0(GamMan *arg0, int arg1, int arg2, int arg3)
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
        for (int i = 0; D_002FC1F8[i][arg1] != -1; i++) {
            if (arg2 == D_002FC1F8[i][arg1]) {
                ret = D_002FC1F8[i][arg3];
                break;
            }
        }
        break;
    case 5:
        break;
    case 0x63:
        ret = D_002FC1F8[arg2][arg3];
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

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC1D8);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC1E0);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC1E8);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC1F0);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC1F8);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC3D8);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC3E8);

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC3F8);

extern "C" void func_001D84C8(GamTrg0 *arg0, int arg1, int arg2)
{
    int size = arg2 * 2;
    arg0->m_keys = (unsigned short *)D_006E9800.alloc(size, "game/gamstat.cpp", 0x1F, 0, 2);
    arg0->m_vals = (unsigned short *)D_006E9800.alloc(size, "game/gamstat.cpp", 0x21, 0, 2);
    memset(arg0->m_keys, 0, size);
    memset(arg0->m_vals, 0, size);
    arg0->m_defaultVal = arg1;
    arg0->m_count = arg2;
    arg0->m_unk14 = 0;
    arg0->m_unk10 = 0;
}

INCLUDE_RODATA("asm/nonmatchings/game/gamstat", D_002FC418);
