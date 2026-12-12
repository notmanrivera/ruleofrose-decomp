#ifndef MAG_MAGSCENE_ACTOR_H
#define MAG_MAGSCENE_ACTOR_H

#include "mag/magscene.h"

inline void setMagSceneActorHide(MagScene &scene, int theNo, bool theHide)
{
    scene.m_actor[theNo].setHide(theHide);
}

#endif
