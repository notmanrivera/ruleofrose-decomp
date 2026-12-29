// unk/00140030.cpp: loads a map's sky model ("tenkyu").
#include "ror.h"
#include "sdk/string.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "mag/magscene.h"
#include "mag/magscenefocus.h"
#include "mw/i3d.h"

extern "C" int strncasecmp(const char *, const char *, unsigned int);
extern BedMemory g_bedMemory;        // the global heap
extern "C" void tenkyuInitMotion(MagScene *scene, MagTenkyu *tenkyu, void *animData);

// Loads "tenkyu.rpk" of thePack into map slot theNo: its model and, when the
// pack starts with a motion, the node animation.
extern "C" void sceneLoadTenkyu(MagScene *self, int theNo, BedPfh *thePack, I3dDraw *theDraw)
{
    int packIdx = thePack->getIndex("tenkyu.rpk");
    if (packIdx == -1) {
        return;
    }
    BedPfh pfh(thePack->getFileTop(packIdx));
    MagTenkyu *info = &self->m_map[theNo].m_tenkyu;
    packIdx = 0;
    void *anim = 0;
    if (strncasecmp((const char *)pfh.getFileTop(0), "I3D_I3M", 7) == 0) {
        anim = pfh.getFileTop(0);
        packIdx = 1;
        i3mRootUnpackMotion(anim);
    }
    int size = pfh.getFileSize(packIdx);
    void *rootBuf = g_bedMemory.alloc(size, -1);
    info->m_root = (tag_I3rRoot_s *)rootBuf;
    memcpy(rootBuf, pfh.getFileTop(packIdx), size);
    i3rRootUnpackRoot(info->m_root);
    MagSceneTexInfo *tex = &self->m_tex_info;
    tex->loadPack(&pfh, info->m_root, 1, self->m_sepiaOn);
    tex->sendToDraw(theDraw);
    i3rRootAssignTextures(info->m_root, tex->m_tex_info, tex->m_num_tex);
    if (anim) {
        info->m_num = i3rRootGetRootNodeCount(info->m_root);
        info->m_mat = (float (*)[4][4])g_bedMemory.alloc(info->m_num * 0x44, -1);
        info->m_speed = (float *)(info->m_mat + info->m_num);
        tenkyuInitMotion(self, info, anim);
    } else {
        info->m_num = 0;
        info->m_mat = 0;
        info->m_speed = 0;
    }
}
