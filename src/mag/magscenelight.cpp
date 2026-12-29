// mag/magscenelight.cpp: MagScene's lights and shadow light.
#include "mag/magscene.h"
#include "dog/doglightpool.h"

#define MAG_MAX_LIGHT_TYPE 6

extern "C" void mimuPrintVec(float *theColor);






















void MagScene::func_0013F49C(int theNo)
{
    ASSERT(theNo < (8));
}























void MagScene::clearLightSet(int theNo)
{
    ASSERT(theNo < (8));
    ((DogLightPool *)m_light_pool)->clearSet(theNo);
}


























void MagScene::setLightSet(int *theNum, int theNo)
{
    ASSERT(theNo < (8));

    ASSERT(theNum);
    ((DogLightPool *)m_light_pool)->setSet(theNo, theNum);
    if (theNo == 0) {
        if (theNum[2] > 0) {
            return setShadowLight(2, 0);
        } else if (theNum[3] > 0) {
            return setShadowLight(3, 0);
        } else if (theNum[5] > 0) {
            return setShadowLight(5, 0);
        } else if (theNum[1] > 0) {
            setShadowLight(1, 0);
        }
    }
}


























void MagScene::loadLights(int *theData)
{
    ASSERT(theData);
    DogLightPool *pool = (DogLightPool *)m_light_pool;
    float *p = (float *)(theData + 4);
    pool->release();
    pool->init();
    int numDirect = theData[0];
    int numPoint = theData[1];
    int shadow = theData[2];
    float color[4];
    int id = pool->allocID(0);
    pool->setID(0, 0, id);
    pool->setID(1, 0, id);
    color[0] = p[0];
    color[1] = p[1];
    color[2] = p[2];
    color[3] = 1.0f;
    p += 4;
    mimuPrintVec(color);
    setLightParam(0, id, 2, color, -1);
    if (numDirect > 0) {
        int id1 = pool->allocID(1);
        pool->setID(1, 1, id1);
        color[0] = p[0];
        color[1] = p[1];
        color[2] = p[2];
        color[3] = 0.0f;
        mimuPrintVec(color);
        setLightParam(1, id1, 2, color, -1);
        setLightParam(1, id1, 1, (float *)(theData + 11), -1);
        if (shadow == 0) {
            setShadowLight(1, id1);
        }
        p += 8;
        shadow--;
    }
    for (int i = 0; i < numPoint; i++) {
        int id2 = pool->allocID(2);
        pool->setID(1, 2, id2);
        float f = p[6];
        color[0] = p[0] * f;
        color[1] = p[1] * f;
        color[2] = p[2] * f;
        color[3] = 0.0f;
        mimuPrintVec(color);
        setLightParam(2, id2, 2, color, -1);
        setLightParam(2, id2, 0, p + 3, -1);
        if (shadow == 0) {
            setShadowLight(2, id2);
        }
        shadow--;
        p += 8;
    }
}

void MagScene::makeAmbientSet()
{
    DogLightPool *pool = (DogLightPool *)m_light_pool;
    float ambient[] = { 0.75f, 0.75f, 0.75f, 1.0f };
    int id = pool->allocID(0);
    pool->setID(6, 0, id);
    setLightParam(0, id, 2, ambient, -1);
}



















































































void MagScene::setLightParam(int theType, int theID, int theMode, float *theColor, int theNo)
{
    DogLightPool *pool = (DogLightPool *)m_light_pool;
    ASSERT(theNo < (8));
    if (theNo < 0) {
        pool->setParam(theType, theID, theMode, theColor);
    } else {
        pool->setSetParam(theType, theID, theMode, theColor, theNo);
    }
}












void MagScene::getLightParam(int theType, int theID, int theMode, float *theA, int theNo)
{
    DogLightPool *pool = (DogLightPool *)m_light_pool;
    ASSERT(theNo < (8));
    ASSERT(theA);
    if (theNo < 0) {
        pool->getParam(theType, theID, theMode, theA);
    } else {
        pool->getSetParam(theType, theID, theMode, theA, theNo);
    }
}












void MagScene::copyLightSet(int theD, int theS)
{
    ASSERT(theD >=0 && theD < (8));
    ASSERT(theS >=0 && theS < (8));
    ASSERT(theD != theS);
    ((DogLightPool *)m_light_pool)->copySet(theD, theS);
}

static const float ShadowAmbient[4] __attribute__((aligned(16))) = { 0.0f, 0.0f, 0.0f, 0.0f };


















void MagScene::setShadowLight(int theLight, int theNo)
{
    ASSERT(theLight >= 0 && theLight < MAG_MAX_LIGHT_TYPE);
    ASSERT(theNo >= 0);
    i3dRenderDataClearLights((I3dLightList *)m_shadow);





    ASSERT((((int)(&ShadowAmbient)) & 0x0f) == 0);
    i3dCopyColorQuad((float *)m_shadow, (const float *)&ShadowAmbient);
    m_shadow_type = theLight;
    switch (theLight) {
    case 2: {
        const DogLightPool *pool = (const DogLightPool *)m_light_pool;
        m_shadow_light = (void *)pool->getPoint(theNo);
        m_shadow_point_on = 1;
        m_shadow_point = m_shadowBuf;
        break;
    }
    case 3: {
        const DogLightPool *pool = (const DogLightPool *)m_light_pool;
        m_shadow_light = (void *)pool->getSpot(theNo);
        m_shadow_point_on = 1;
        m_shadow_point = m_shadowBuf;
        break;
    }
    case 1: {
        const DogLightPool *pool = (const DogLightPool *)m_light_pool;
        m_shadow_light = (void *)pool->getDirect(theNo);
        m_shadow_direct_on = 1;
        m_shadow_direct = m_shadowBuf;
        break;
    }
    default:
        m_shadow_light = 0;
    }
}
