// mag/maglifenoise.h: MagLifeNoise, the screen noise MagScene draws over
// the picture (MagSceneSpriteStorage::m_noise). The class name comes from
// its vtable and RTTI; mag/maglifetest.cpp defines its methods. Field
// names are ours.
#ifndef MAG_MAGLIFENOISE_H
#define MAG_MAGLIFENOISE_H

#include "mag/maglife.h"

class MagLifeNoise : public MagLife {
public:
    int m_level;                    // +0x30: noise strength; drawn only while nonzero (func_00130DE0 sets it)
    int m_tex;                      // +0x34: the "noise" texture (MagScene::m_common_tex[1])
    MagLifeNoise();
    virtual ~MagLifeNoise() {}
    virtual void render(tag_I3dRenderStage_s *theStage);
};
STATIC_ASSERT(sizeof(MagLifeNoise) == 0x38, MagLifeNoise_size);

extern "C" void func_00130DE0(MagLifeNoise *self, int theLevel);   // sets m_level

#endif
