// mag/magscenetenkyu.cpp: MagScene's "tenkyu" (sky dome) parts: its light
// set and its models. Names are ours.
//
// Matching decompilation. The ASSERT must stay on line 80 (0x50).

#include "mag/magscene.h"
#include "dog/doglightpool.h"
#include "dog/dogtexinfo.h"
#include "bed/bedmemory.h"
#include "mw/i3d.h"

extern BedMemory g_bedMemory;        // the global heap










// 0x0013FE64: gives every light set in theMask the light theType (a new one
// from the pool at +0x2050); returns its id, or < 0.
int MagScene::addLight(int theType, int theMask)
{
    DogLightPool *pool = m_light_pool;
    int id = pool->allocID(theType);
    if (id >= 0) {
        int bit = 1;
        for (int set = 0; set < 9; set++) {
            if (theMask & bit) {
                pool->setID(set, theType, id);
            }
            bit <<= 1;
        }
    }
    return id;
}

// 0x0013FF00: frees slot theNo: its model and the textures it used.
void MagScene::removeTenkyu(int theNo)
{
    MagTenkyu *s = &m_map[theNo].m_tenkyu;
    if (s->m_root) {
        int n = i3rRootGetRootTexCount(s->m_root);
        for (int i = 0; i < n; i++) {
            const char *psz = i3rRootGetRootTexName(s->m_root, i);































            ASSERT(psz!=__null);
            DogTexInfo *tex = &m_tex_info;
            int no = tex->find(psz);
            if (no >= 0) {
                tex->releaseTex(no);
            }
        }
        g_bedMemory.free(s->m_root);
        s->m_root = 0;
    }
    if (s->m_mat) {
        g_bedMemory.free(s->m_mat);
        s->m_mat = 0;
        s->m_speed = 0;
    }
    s->m_num = 0;
}
