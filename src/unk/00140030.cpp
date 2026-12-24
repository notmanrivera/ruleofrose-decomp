// unk/00140030.cpp: loads a map's sky model ("tenkyu").
#include "ror.h"
#include "sdk/string.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "mag/magscene.h"
#include "mag/magscenefocus.h"
#include "mw/i3d.h"

extern "C" int strncasecmp(const char *, const char *, unsigned int);
extern BedMemory D_006E9800;        // the global heap
extern "C" void func_00140390(MagScene *arg0, MagSceneFocusAnimInfo *arg1, void *arg2);

// Loads "tenkyu.rpk" of thePack into map slot theNo: its model and, when the
// pack starts with a motion, the node animation.
extern "C" void func_00140030(MagScene *self, int theNo, BedPfh *thePack, I3dDraw *theDraw)
{
    int i = thePack->getIndex("tenkyu.rpk");
    if (i == -1) {
        return;
    }
    BedPfh pfh(thePack->getFileTop(i));
    MagSceneFocusAnimInfo *info = (MagSceneFocusAnimInfo *)&self->m_map[theNo].m_unk504;
    i = 0;
    void *anim = 0;
    if (strncasecmp((const char *)pfh.getFileTop(0), "I3D_I3M", 7) == 0) {
        anim = pfh.getFileTop(0);
        i = 1;
        func_0022B518(anim);
    }
    int size = pfh.getFileSize(i);
    void *p = D_006E9800.alloc(size, -1);
    info->m_root = (tag_I3rRoot_s *)p;
    memcpy(p, pfh.getFileTop(i), size);
    func_0022B330(info->m_root);
    MagSceneTexInfo *tex = &self->m_tex_info;
    tex->loadPack(&pfh, info->m_root, 1, self->m_unk022CC);
    tex->func_0011756C(theDraw);
    func_0021A5B0(info->m_root, tex->m_tex_info, tex->m_num_tex);
    if (anim) {
        info->m_num = func_0022B370(info->m_root);
        info->m_mat = (float (*)[4][4])D_006E9800.alloc(info->m_num * 0x44, -1);
        info->m_speed = (float *)(info->m_mat + info->m_num);
        func_00140390(self, info, anim);
    } else {
        info->m_num = 0;
        info->m_mat = 0;
        info->m_speed = 0;
    }
}
