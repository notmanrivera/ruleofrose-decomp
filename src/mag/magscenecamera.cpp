#include "include_asm.h"
#include "mag/magscenecamera.h"
#include "sdk/math.h"
static inline void setVec3(DogVector *dst, const DogVector *src)
{
    dst->m_x = src->m_x;
    dst->m_y = src->m_y;
    dst->m_z = src->m_z;
    dst->m_w = 0.0f;
}
static inline void subVec3(DogVector *dst, const DogVector *src)
{
    dst->m_x -= src->m_x;
    dst->m_w = 0.0f;
    dst->m_y -= src->m_y;
    dst->m_z -= src->m_z;
}
extern const char D_002EE768[];
extern const char D_002EE778[];
static inline bool isAliveModel(const DogModel *model)
{
    if (model->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(model->m_i3r_root)) ? (void)0 : ror_assert(D_002EE768, 248, D_002EE778));
    }
    return model->m_i3r_root != __null;
}
extern const char D_002EE5D0[];
extern const char D_002EE5E8[];

INCLUDE_RODATA("asm/nonmatchings/mag/magscenecamera", D_002EE5D0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenecamera", D_002EE5E8);

extern "C" void camPathGetWork(MagScene *self, MagCamWork &theWork, MagCamPathData *ppath)
{
    int numpos = ppath->m_pos_num;
    if (!(numpos > 0 && numpos < 256)) {
        ror_assert(D_002EE5D0, 0x42, D_002EE5E8);
    }
    if (numpos >= 2) {
        int segIdx = ppath->m_segIdx;
        if (segIdx < 0 || segIdx > numpos - 1) {
            ror_assert(D_002EE5D0, 0x47, "pa >= 0 && pa <= numpos-1");
        }
        float segFrac = ppath->m_segFrac;
        if (!(segFrac >= 0.0f && segFrac < 1.0f)) {
            ror_assert(D_002EE5D0, 0x4A, "pb >= 0.0f && pb < 1.0f");
        }
        DogVector *ppos = ppath->getPos();
        int nextIdx;
        int curIdx = segIdx;
        if (ppath->m_isLoop == 0) {
            if (segIdx == numpos - 1) {
                if (segFrac != 0.0f) {
                    ror_assert(D_002EE5D0, 0x55, "pb == 0.0f");
                }
                curIdx = numpos - 2;
            }
            nextIdx = curIdx + 1;
        } else {
            nextIdx = (segIdx + 1) % numpos;
        }
        DogVector *pt1Vec = &ppos[curIdx];
        DogVector *pt2Vec = &ppos[nextIdx];
        DogVector pt1(&pt1Vec->m_x);
        pt1.m_w = 0.0f;
        DogVector pt2(&pt2Vec->m_x);
        pt2.m_w = 0.0f;
        theWork.m_distance = pt2Vec->m_w;
        if (!(theWork.m_distance > 0.0f)) {
            ror_assert(D_002EE5D0, 0x6B, "theWork.m_distance > 0.0f");
        }
        if (segFrac == 0.0f) {
            DogVector *curVec = &ppos[segIdx];
            theWork.m_pos.m_x = curVec->m_x;
            theWork.m_pos.m_y = curVec->m_y;
            theWork.m_pos.m_z = curVec->m_z;
            theWork.m_pos.m_w = 1.0f;
        } else {
            if (segIdx != curIdx) {
                ror_assert(D_002EE5D0, 0x77, "pa == pa1");
            }
            vecLerp(&theWork.m_pos.m_x, &pt1.m_x, &pt2.m_x, segFrac);
        }
        DogVector *pdir = &theWork.m_dir;
        *pdir = pt2;
        pdir->set(pdir->m_x - pt1.m_x, pdir->m_y - pt1.m_y, pdir->m_z - pt1.m_z);
        pdir->m_x /= theWork.m_distance;
        theWork.m_dir.m_w = 0.0f;
        theWork.m_dir.m_y /= theWork.m_distance;
        theWork.m_dir.m_z /= theWork.m_distance;
    }
}

extern "C" void func_0013C928(MagScene *) {
}

extern "C" void sceneSaveCamera(MagScene *scene)
{
    scene->getCamera()->save();
    scene->m_cam_save_mode = scene->m_cam_mode;
    scene->m_cam_save_act = scene->m_cam_actor;
    scene->m_cam_save_max = scene->m_cam_max_dist;
    scene->m_cam_save_min = scene->m_cam_min_dist;
    scene->m_cam_save_path = scene->m_cam_path_no;
    scene->m_cam_save_map = scene->m_cam_map_no;
    scene->m_cam_save_cnt++;
}

extern "C" void sceneRestoreCamera(MagScene *scene)
{
    scene->getCamera()->restore();
    scene->m_cam_mode = scene->m_cam_save_mode;
    scene->m_cam_actor = scene->m_cam_save_act;
    scene->m_cam_max_dist = scene->m_cam_save_max;
    scene->m_cam_min_dist = scene->m_cam_save_min;
    scene->m_cam_path_no = scene->m_cam_save_path;
    scene->m_cam_map_no = scene->m_cam_save_map;
    scene->m_cam_save_cnt--;
}

static inline int getCameraMaxPath(MagScene *self, int mapIdx)
{
    if (!(mapIdx >= 0 && mapIdx < 4)) {
        ror_assert("mag/magscene.h", 0x330, "no >= 0 && no < MAX_MAP_MODEL");
    }
    return self->m_map[mapIdx].m_path_num;
}

static inline void setPos(DogEntity *entity, float x, float y, float z)
{
    entity->m_pos.m_x = x;
    entity->m_pos.m_y = y;
    entity->m_pos.m_z = z;
    entity->m_dirty = 1;
}

static inline void setCameraFallback(MagScene *self, int *theOpt)
{
    if (theOpt != 0) {
        self->m_cam_actor = theOpt[2];
    }
    DogCamera *cam = self->getCamera();
    cam->setParent(&self->m_actor[self->m_cam_actor]);
    setPos(cam, 0.0f, -150.0f, -500.0f);
    cam->setRot(-0.16999999f, 0.0f, 0.0f);
}

extern "C" void setCameraMode__8MagSceneiiPi(MagScene *self, int theMode, int theParam, int *theOpt)
{
    MagCamPathData *ppath;
    self->m_cam_mode = theMode;
    switch (theMode) {
    case 1:
        self->getCamera()->setParent(0);
        self->m_cam_actor = theParam;
        break;
    case 2:
        if (!(0 <= theParam && theParam < 128)) {
            ror_assert(D_002EE5D0, 0xBE, "0 <= theParam && theParam < 128");
        }
        {
            DogCamera *cam = self->getCamera();
            cam->setParent(&self->m_actor[theParam]);
            setPos(cam, 0.0f, -50.0f, -50.0f);
            cam->setRot(-0.5f, 0.0f, 0.0f);
        }
        self->m_cam_actor = theParam;
        break;
    case 0:
        self->getCamera()->setParent(0);
        break;
    case 3:
        if (self->m_map[0].m_path == 0) {
            setCameraFallback(self, theOpt);
        } else {
            DogCamera *cam = self->getCamera();
            cam->setParent(0);
            self->m_cam_path_no = 0;
            self->m_cam_map_no = 0;
            ppath = self->m_map[0].m_path[0];
            cam->m_fov = (ppath->m_fov * DOG_PI) / 180.0f;
            if (theOpt != 0) {
                if (theOpt[0] > 0) {
                    self->m_cam_min_dist = (float)theOpt[0];
                }
                if (theOpt[1] > 0) {
                    self->m_cam_max_dist = (float)theOpt[1];
                }
                if (theOpt[2] > 0) {
                    self->m_cam_actor = theOpt[2];
                }
            }
        }
        break;
    case 4:
        if (self->m_map[0].m_path == 0) {
            setCameraFallback(self, theOpt);
        } else {
            int mapNo = theParam >> 8;
            int pathNo = theParam & 0xFF;
            if (pathNo < getCameraMaxPath(self, mapNo)) {
                self->getCamera()->setParent(0);
                self->m_cam_path_no = pathNo;
                self->m_cam_map_no = mapNo;
                if (!(0 <= self->m_cam_map_no && self->m_cam_map_no < 4)) {
                    ror_assert(D_002EE5D0, 0x10D, "0 <= m_cam_map_no && m_cam_map_no < MAX_MAP_MODEL");
                }
                if (!(0 <= self->m_cam_path_no && self->m_cam_path_no < getCameraMaxPath(self, self->m_cam_map_no))) {
                    ror_assert(D_002EE5D0, 0x10E, "0 <= m_cam_path_no && m_cam_path_no < getCameraMaxPath( m_cam_map_no )");
                }
                ppath = self->m_map[self->m_cam_map_no].m_path[self->m_cam_path_no];
                self->getCamera()->m_fov = (ppath->m_fov * DOG_PI) / 180.0f;
                if (theOpt != 0) {
                    if (theOpt[0] > 0) {
                        self->m_cam_min_dist = (float)theOpt[0];
                    }
                    if (theOpt[1] > 0) {
                        self->m_cam_max_dist = (float)theOpt[1];
                    }
                    if (theOpt[2] >= 0) {
                        self->m_cam_actor = theOpt[2];
                    }
                }
            }
        }
        break;
    case 5:
        if (self->m_map[0].m_path == 0) {
            setCameraFallback(self, theOpt);
        } else {
            DogCamera *cam = self->getCamera();
            cam->setParent(0);
            self->m_cam_path_no = theParam & 0xFF;
            self->m_cam_map_no = theParam >> 8;
            ppath =
                self->m_map[self->m_cam_map_no].m_path[self->m_cam_path_no];
            cam->m_fov = (ppath->m_fov * DOG_PI) / 180.0f;
            if (theOpt != 0) {
                if (theOpt[0] > 0) {
                    ppath->m_segIdx = theOpt[0];
                }
                if (theOpt[1] > 0) {
                    ppath->m_segFrac = (float)theOpt[1] / 1000.0f;
                }
                if (theOpt[2] >= 0) {
                    self->m_cam_actor = theOpt[2];
                }
            } else {
                ppath->m_segIdx = 0;
                ppath->m_segFrac = 0.0f;
            }
        }
        break;
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenecamera", D_002EE768);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenecamera", D_002EE778);

extern "C" void camPathSettle(MagScene *self, float fparg0)
{
    if ((unsigned int)(self->m_cam_mode - 3) < 2U && self->m_cam_actor >= 0) {
        if (isAliveModel(&self->m_actor[self->m_cam_actor])) {
            DogVector pos;
            pos = self->m_actor[self->m_cam_actor].m_pos;
            pos.m_y -= 120.0f;
            MagCamPathData *ppath = self->m_map[self->m_cam_map_no].m_path[self->m_cam_path_no];
            DogVector *ppos = ppath->getPos();
            if (ppath->m_pos_num == 0) {
                ror_assert(D_002EE5D0, 0x177, "ppath->m_pos_num > 0");
            }
            if (ppath->m_pos_num == 1) {
                sceneInterpolateCameraPath(self, ppos, 0, 0.0f, ppath->m_pos_num);
                self->getCamera()->lookAt(pos, 0);
            } else {
                int idx = sceneFindCameraPathPoint(self, ppath, &pos, fparg0);
                if (idx < ppath->m_pos_num - 1) {
                    ppath->m_segIdx = idx;
                    ppath->m_segFrac = 0.0f;
                } else {
                    ppath->m_segIdx = ppath->m_pos_num - 2;
                    ppath->m_segFrac = 0.9f;
                }
                float prev = 0.0f;
                for (int i = 0; i < 1000; i++) {
                    float cur = sceneUpdateCameraPath(self, ppath, &pos, 0);
                    float diff = prev - cur;
                    prev = cur;
                    if (diff < 5.0f && diff > -5.0f) {
                        break;
                    }
                    sceneInterpolateCameraPath(self, ppos, ppath->m_segIdx, ppath->m_segFrac, ppath->m_pos_num);
                }
                self->getCamera()->lookAt(pos, 0);
            }
        }
    }
}

extern "C" float sceneGetCameraPathPos(MagScene *scene)
{
    MagCamPathData *path = scene->m_map[scene->m_cam_map_no].m_path[scene->m_cam_path_no];
    return (float)path->m_segIdx + path->m_segFrac;
}

extern "C" void sceneSetCameraPathPos(MagScene *scene, float fparg0)
{
    float ipart;
    MagCamPathData *path = scene->m_map[scene->m_cam_map_no].m_path[scene->m_cam_path_no];
    path->m_segFrac = modff(fparg0, &ipart);
    path->m_segIdx = (int)ipart;
}

extern "C" int getCameraMode__8MagScenePi(MagScene *scene, int *outMode)
{
    if (outMode != 0) {
        outMode[0] = scene->m_cam_mode;
        outMode[1] = scene->m_cam_actor;
    }
    return scene->m_cam_mode;
}


extern "C" void camPathSwitch(MagScene *self)
{
    if ((unsigned int)(self->m_cam_mode - 3) < 2U && self->m_cam_actor >= 0) {
        if (isAliveModel(&self->m_actor[self->m_cam_actor])) {
            if (self->m_cam_map_no < 0) {
                ror_assert(D_002EE5D0, 0x1DC, "m_cam_map_no >= 0");
            }
            if (self->m_cam_path_no < 0) {
                ror_assert(D_002EE5D0, 0x1DD, "m_cam_path_no >= 0");
            }
            MagCamPathData *ppath = self->m_map[self->m_cam_map_no].m_path[self->m_cam_path_no];
            int numpos = ppath->m_pos_num;
            if (numpos == 1) {
                if (ppath->m_switchMode == 1) {
                    ppath->m_pathIdx = (ppath->m_pathIdx + 1) & 1;
                    self->m_cam_slide_count = 0;
                    self->m_cam_mode |= 0x10;
                }
            } else {
                DogVector pos;
                pos = self->m_actor[self->m_cam_actor].m_pos;
                pos.m_y -= 120.0f;
                MagCamWork work;
                MagCamWork *pwork = &work;
                camPathGetWork(self, *pwork, ppath);
                DogVector delta = pos;
                DogVector *pdelta = &delta;
                pdelta->m_x -= pwork->m_pos.m_x;
                delta.m_w = 0.0f;
                delta.m_y -= work.m_pos.m_y;
                delta.m_z -= work.m_pos.m_z;
                float dist = pwork->m_distance;
                float projFrac = vecDot(&pdelta->m_x, &pwork->m_dir.m_x) / dist;
                float segFrac = ppath->m_segFrac;
                int segIdx = ppath->m_segIdx;
                float segPos = (float)segIdx + segFrac;
                segPos += projFrac * 2.0f;
                int newSegIdx;
                float newSegFrac;
                if (segPos < 0.0f) {
                    newSegFrac = 0.0f;
                    newSegIdx = 0;
                } else if (segPos > (float)(numpos - 1)) {
                    newSegIdx = numpos - 1;
                    newSegFrac = 0.0f;
                } else {
                    float ipart;
                    newSegFrac = modff(segPos, &ipart);
                    newSegIdx = (int)ipart;
                }
                if (newSegIdx != segIdx || newSegFrac != segFrac) {
                    ppath->m_slideSegIdx = newSegIdx;
                    ppath->m_slideSegFrac = newSegFrac;
                    self->m_cam_slide_count = 0;
                    self->m_cam_mode |= 0x10;
                }
            }
        }
    }
}

extern "C" float sceneUpdateCameraPath(MagScene *self, MagCamPathData *thePath, const DogVector *thePos, int theFlag)
{
    if (!thePath) {
        ror_assert(D_002EE5D0, 0x238, "thePath");
    }
    int mode = -1;
    {
        int codeIdx = thePath->m_speedCode - 'a';
        if (codeIdx >= 0 && codeIdx < 8) {
            mode = (codeIdx >> 2) & 1;
        }
    }
    float maxDist;
    float minDist;
    minDist = self->m_cam_min_dist;
    maxDist = self->m_cam_max_dist;
    {
        int codeIdx = thePath->m_distCode - 'a';
        if (codeIdx >= 0 && codeIdx < 26) {
            maxDist = (float)(codeIdx * 20 + 100);
            minDist = maxDist;
        }
    }
    {
        int codeIdx = thePath->m_bandCode - 'a';
        if (codeIdx >= 0 && codeIdx < 26) {
            float bandDelta = (float)(codeIdx * 10);
            minDist -= bandDelta;
            maxDist += bandDelta;
        }
    }
    int numpos = thePath->m_pos_num;
    int isLoop = thePath->m_isLoop;
    if (!(numpos > 0 && numpos < 256)) {
        ror_assert(D_002EE5D0, 0x27C, D_002EE5E8);
    }
    DogVector *ppos;
    float distSq;
    if (numpos >= 2) {
        MagCamWork work;
        ppos = thePath->getPos();
        camPathGetWork(self, work, thePath);
        DogVector delta = *thePos;
        subVec3(&delta, &work.m_pos);
        float len = vecLength(&delta.m_x);
        float rate = 0.0f;
        if (len > maxDist) {
            rate = (len - maxDist) / len;
        } else if (len < minDist) {
            rate = (len - minDist) / len;
        }
        if (rate == 0.0f) {
            distSq = len * len;
        } else {
            float dist = work.m_distance;
            float dot = vecDot(&delta.m_x, &work.m_dir.m_x);
            float step = dot * rate;
            step /= dist;
            if (mode != 0) {
                step *= 0.099999996f;
            }
            float segPos = (float)thePath->m_segIdx + thePath->m_segFrac;
            segPos += step;
            int segIdx;
            float newSegFrac;
            if (isLoop == 0) {
                if (segPos < 0.0f) {
                    newSegFrac = 0.0f;
                    segIdx = 0;
                } else if (segPos > (float)(numpos - 1)) {
                    segIdx = numpos - 1;
                    newSegFrac = 0.0f;
                } else {
                    float ipart;
                    newSegFrac = modff(segPos, &ipart);
                    segIdx = (int)ipart;
                }
            } else {
                float numPosFloat = (float)numpos;
                if (segPos < 0.0f) {
                    segPos += numPosFloat;
                } else if (segPos >= numPosFloat) {
                    segPos -= numPosFloat;
                }
                float ipart;
                newSegFrac = modff(segPos, &ipart);
                segIdx = (int)ipart;
            }
            if (!(segIdx >= 0 && segIdx < 256)) {
                ror_assert(D_002EE5D0, 0x2D1, "na >= 0 && na < 256");
            }
            if (!(segIdx >= 0 && segIdx < numpos)) {
                ror_assert(D_002EE5D0, 0x2D2, "na >= 0 && na < numpos");
            }
            DogVector pt1, pt2;
            int next = (segIdx + 1) % numpos;
            setVec3(&pt1, &ppos[segIdx]);
            setVec3(&pt2, &ppos[next]);
            DogVector lerpPos;
            vecLerp(&lerpPos.m_x, &pt1.m_x, &pt2.m_x, newSegFrac);
            delta = *thePos;
            subVec3(&delta, &lerpPos);
            float newLen = vecLength(&delta.m_x);
            int accept = 0;
            if (len > maxDist) {
                if (newLen <= maxDist || newLen < len) {
                    accept = 1;
                }
            } else if (len < minDist) {
                if (newLen >= minDist || newLen > len) {
                    accept = 1;
                }
            }
            if (accept) {
                thePath->m_segIdx = segIdx;
                thePath->m_segFrac = newSegFrac;
                distSq = newLen * newLen;
            } else {
                distSq = len * len;
            }
        }
    } else {
        if (thePath->m_switchMode == 0) {
            ppos = thePath->getPos();
        } else {
            ppos = thePath[thePath->m_pathIdx & 1].getPos();
        }
        float deltaX = ppos->m_x - thePos->m_x;
        float deltaY = ppos->m_y - thePos->m_y;
        float deltaZ = ppos->m_z - thePos->m_z;
        distSq = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
    }
    float minDistSq = minDist * minDist;
    float maxDistSq = maxDist * maxDist;
    float score = 1000000.0f;
    if (distSq >= maxDistSq) {
        score -= distSq - maxDistSq;
    } else if (distSq < minDistSq) {
        score -= minDistSq - distSq;
    }
    if (theFlag & 1) {
        float segFrac = thePath->m_segFrac;
        DogVector pt1, pt2, camPos;
        DogVector *segPt = &ppos[thePath->m_segIdx];
        if (segFrac != 0.0f) {
            setVec3(&pt1, segPt);
            setVec3(&pt2, segPt + 1);
            vecLerp(&camPos.m_x, &pt1.m_x, &pt2.m_x, segFrac);
        } else {
            setVec3(&camPos, segPt);
        }
        DogModelHit hit;
        hit.m_node = -1;
        float hitDist = sceneCollideSegment(self, &hit, &camPos, (DogVector *)thePos, -1);
        if (hitDist >= 0.0f && hitDist <= 1.0f) {
            score -= -1000000.0f;
        }
    }
    return score;
}

// The smaller of the two. Writing the result back to a is what makes the
// compiler start from a and overwrite it (daddu, movn).
static inline int minI(int lhs, int rhs)
{
    int minNum;
    if (lhs <= rhs) {
        minNum = lhs;
    } else {
        minNum = rhs;
    }
    lhs = minNum;
    return lhs;
}
static inline void subV(DogVector *lhs, const DogVector *rhs)
{
    lhs->m_x -= rhs->m_x;
    lhs->m_y -= rhs->m_y;
    lhs->m_z -= rhs->m_z;
}
extern "C" int sceneFindCameraPathPoint(MagScene *scene, MagCamPathData *path, const DogVector *targetPos, float fparg0)
{
    int posCount = path->m_pos_num;
    if (posCount < 2) {
        return 0;
    }
    DogVector *pos = path->getPos();
    if (fparg0 >= 0.0f && fparg0 <= 100.0f) {
        return (int)(fparg0 * ((float)posCount - 1.0f) / 100.0f);
    }
    int max = posCount - 1;
    int i = minI(0, max);
    float bestDist = 1e8f;
    int best = 0;
    for (; i < max; i++) {
        DogVector ptVec;
        ptVec.m_x = pos[i].m_x;
        ptVec.m_y = pos[i].m_y;
        ptVec.m_z = pos[i].m_z;
        ptVec.m_w = 0.0f;
        DogVector deltaVec;
        deltaVec = *targetPos;
        subV(&deltaVec, &ptVec);
        deltaVec.m_w = 0.0f;
        float dist = vecLength(&deltaVec.m_x);
        if (dist < bestDist && dist > 500.0f) {
            bestDist = dist;
            best = i;
        }
    }
    return best;
}

extern "C" void sceneInterpolateCameraPath(MagScene *self, const DogVector *thePos, int theI, float theF, int theMax)
{
    if (!thePos) {
        ror_assert(D_002EE5D0, 0x398, "thePos");
    }
    if (!(theI >= 0 && theI < theMax)) {
        ror_assert(D_002EE5D0, 0x399, "theI >= 0 && theI < theMax");
    }
    if (!(theF >= 0.0f && theF <= 1.0f)) {
        ror_assert(D_002EE5D0, 0x39A, "theF >= 0.0f && theF <= 1.0f");
    }
    const DogVector *pt1 = thePos + theI;
    float z = pt1->m_z;
    float y = pt1->m_y;
    float x = pt1->m_x;
    const DogVector *pt2 = thePos + (theI + 1) % theMax;
    if (theF > 0.0f) {
        x += (pt2->m_x - x) * theF;
        y += (pt2->m_y - y) * theF;
        z += (pt2->m_z - z) * theF;
    }
    DogCamera *cam = self->getCamera();
    cam->m_pos.m_x = x;
    cam->m_pos.m_y = y;
    cam->m_pos.m_z = z;
    cam->m_dirty = 1;
}
