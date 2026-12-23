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
static inline bool isAliveModel(const DogModel *m)
{
    if (m->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(m->m_i3r_root)) ? (void)0 : ror_assert(D_002EE768, 248, D_002EE778));
    }
    return m->m_i3r_root != __null;
}
extern const char D_002EE5D0[];
extern const char D_002EE5E8[];

INCLUDE_RODATA("asm/nonmatchings/mag/magscenecamera", D_002EE5D0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenecamera", D_002EE5E8);

// NON_MATCHING: 10/177 differ, 7 edits
#ifdef NON_MATCHING
extern "C" void func_0013C664(MagScene *self, MagCamWork &theWork, MagCamPathData *ppath)
{
    int numpos = ppath->m_pos_num;
    if (!(numpos > 0 && numpos < 256)) {
        ror_assert(D_002EE5D0, 0x42, D_002EE5E8);
    }
    if (numpos >= 2) {
        int pa = ppath->m_unk20;
        if (pa < 0 || pa > numpos - 1) {
            ror_assert(D_002EE5D0, 0x47, "pa >= 0 && pa <= numpos-1");
        }
        register float pb PS2_REG("$f20") = ppath->m_unk28;
        if (!(pb >= 0.0f && pb < 1.0f)) {
            ror_assert(D_002EE5D0, 0x4A, "pb >= 0.0f && pb < 1.0f");
        }
        DogVector *ppos = ppath->m_pos;
        int pa1 = pa;
        int pa2;
        if (ppath->m_unk01 == 0) {
            if (pa == numpos - 1) {
                if (pb != 0.0f) {
                    ror_assert(D_002EE5D0, 0x55, "pb == 0.0f");
                }
                pa1 = numpos - 2;
            }
            pa2 = pa1 + 1;
        } else {
            pa2 = (pa + 1) % numpos;
        }
        DogVector *v1 = &ppos[pa1];
        DogVector *v2 = &ppos[pa2];
        DogVector p1(v1->m_x, v1->m_y, v1->m_z, 1.0f);
        p1.m_w = 0.0f;
        DogVector p2(v2->m_x, v2->m_y, v2->m_z, 1.0f);
        p2.m_w = 0.0f;
        theWork.m_distance = v2->m_w;
        if (!(theWork.m_distance > 0.0f)) {
            ror_assert(D_002EE5D0, 0x6B, "theWork.m_distance > 0.0f");
        }
        if (pb == 0.0f) {
            DogVector *v = &ppos[pa];
            theWork.m_pos.m_x = v->m_x;
            theWork.m_pos.m_y = v->m_y;
            theWork.m_pos.m_z = v->m_z;
            theWork.m_pos.m_w = 1.0f;
        } else {
            if (pa != pa1) {
                ror_assert(D_002EE5D0, 0x77, "pa == pa1");
            }
            vecLerp(&theWork.m_pos.m_x, &p1.m_x, &p2.m_x, pb);
        }
        DogVector *pdir = &theWork.m_dir;
        *pdir = p2;
        pdir->set(pdir->m_x - p1.m_x, pdir->m_y - p1.m_y, pdir->m_z - p1.m_z);
        pdir->m_x /= theWork.m_distance;
        theWork.m_dir.m_w = 0.0f;
        theWork.m_dir.m_y /= theWork.m_distance;
        theWork.m_dir.m_z /= theWork.m_distance;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscenecamera", func_0013C664);
#endif

extern "C" void func_0013C928(MagScene *) {
}

extern "C" void func_0013C930(MagScene *arg0)
{
    arg0->getCamera()->save();
    arg0->m_cam_save_mode = arg0->m_cam_mode;
    arg0->m_cam_save_act = arg0->m_cam_actor;
    arg0->m_cam_save_max = arg0->m_cam_max_dist;
    arg0->m_cam_save_min = arg0->m_cam_min_dist;
    arg0->m_cam_save_path = arg0->m_cam_path_no;
    arg0->m_cam_save_map = arg0->m_cam_map_no;
    arg0->m_cam_save_cnt++;
}

extern "C" void func_0013CA10(MagScene *arg0)
{
    arg0->getCamera()->restore();
    arg0->m_cam_mode = arg0->m_cam_save_mode;
    arg0->m_cam_actor = arg0->m_cam_save_act;
    arg0->m_cam_max_dist = arg0->m_cam_save_max;
    arg0->m_cam_min_dist = arg0->m_cam_save_min;
    arg0->m_cam_path_no = arg0->m_cam_save_path;
    arg0->m_cam_map_no = arg0->m_cam_save_map;
    arg0->m_cam_save_cnt--;
}

// NON_MATCHING: 6/468 differ, 6 edits
#ifdef NON_MATCHING
static inline int getCameraMaxPath(MagScene *self, int no)
{
    if (!(no >= 0 && no < 4)) {
        ror_assert("mag/magscene.h", 0x330, "no >= 0 && no < MAX_MAP_MODEL");
    }
    return ((MagSceneMapModels *)&self->m_unk29540)[no].m_path_num;
}

static inline void setPos(DogEntity *e, float x, float y, float z)
{
    e->m_pos.m_x = x;
    e->m_pos.m_y = y;
    e->m_pos.m_z = z;
    e->m_dirty = 1;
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

extern "C" void func_0013CAF0__8MagSceneii(MagScene *self, int theMode, int theParam, int *theOpt)
{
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
        if (((MagSceneMapModels *)&self->m_unk29540)[0].m_path == 0) {
            setCameraFallback(self, theOpt);
        } else {
            DogCamera *cam = self->getCamera();
            cam->setParent(0);
            self->m_cam_path_no = 0;
            self->m_cam_map_no = 0;
            cam->m_fov = (((MagCamPathData *)((MagSceneMapModels *)&self->m_unk29540)[0].m_path[0])->m_fov * DOG_PI) / 180.0f;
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
        if (((MagSceneMapModels *)&self->m_unk29540)[0].m_path == 0) {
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
                self->getCamera()->m_fov =
                    (((MagCamPathData *)((MagSceneMapModels *)&self->m_unk29540)[self->m_cam_map_no].m_path[self->m_cam_path_no])->m_fov *
                     DOG_PI) /
                    180.0f;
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
        if (((MagSceneMapModels *)&self->m_unk29540)[0].m_path == 0) {
            setCameraFallback(self, theOpt);
        } else {
            DogCamera *cam = self->getCamera();
            cam->setParent(0);
            self->m_cam_path_no = theParam & 0xFF;
            self->m_cam_map_no = theParam >> 8;
            MagCamPathData *ppath =
                (MagCamPathData *)((MagSceneMapModels *)&self->m_unk29540)[self->m_cam_map_no].m_path[self->m_cam_path_no];
            cam->m_fov = (ppath->m_fov * DOG_PI) / 180.0f;
            if (theOpt != 0) {
                if (theOpt[0] > 0) {
                    ppath->m_unk20 = theOpt[0];
                }
                if (theOpt[1] > 0) {
                    ppath->m_unk28 = (float)theOpt[1] / 1000.0f;
                }
                if (theOpt[2] >= 0) {
                    self->m_cam_actor = theOpt[2];
                }
            } else {
                ppath->m_unk20 = 0;
                ppath->m_unk28 = 0.0f;
            }
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscenecamera", func_0013CAF0__8MagSceneii);
#endif

INCLUDE_RODATA("asm/nonmatchings/mag/magscenecamera", D_002EE768);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenecamera", D_002EE778);

extern "C" void func_0013D240(MagScene *self, float fparg0)
{
    if ((unsigned int)(self->m_cam_mode - 3) < 2U && self->m_cam_actor >= 0) {
        if (isAliveModel(&self->m_actor[self->m_cam_actor])) {
            DogVector pos;
            pos = self->m_actor[self->m_cam_actor].m_pos;
            pos.m_y -= 120.0f;
            MagCamPathData *ppath = (MagCamPathData *)self->m_map_data[self->m_cam_map_no].m_path[self->m_cam_path_no];
            DogVector *ppos = ppath->m_pos;
            if (ppath->m_pos_num == 0) {
                ror_assert(D_002EE5D0, 0x177, "ppath->m_pos_num > 0");
            }
            if (ppath->m_pos_num == 1) {
                func_0013E190(self, ppos, 0, 0.0f, ppath->m_pos_num);
                self->getCamera()->lookAt(pos, 0);
            } else {
                int idx = func_0013DFE0(self, ppath, &pos, fparg0);
                if (idx < ppath->m_pos_num - 1) {
                    ppath->m_unk20 = idx;
                    ppath->m_unk28 = 0.0f;
                } else {
                    ppath->m_unk20 = ppath->m_pos_num - 2;
                    ppath->m_unk28 = 0.9f;
                }
                float prev = 0.0f;
                for (int i = 0; i < 1000; i++) {
                    float cur = func_0013D8F8(self, ppath, &pos, 0);
                    float diff = prev - cur;
                    prev = cur;
                    if (diff < 5.0f && diff > -5.0f) {
                        break;
                    }
                    func_0013E190(self, ppos, ppath->m_unk20, ppath->m_unk28, ppath->m_pos_num);
                }
                self->getCamera()->lookAt(pos, 0);
            }
        }
    }
}

extern "C" float func_0013D4D0(MagScene *arg0)
{
    MagUnk29890Sub *p = (*(MagUnk29890 (*)[3])&arg0->m_map_data)[arg0->m_cam_map_no].m_path[arg0->m_cam_path_no];
    return (float)p->m_unk20 + p->m_unk28;
}

extern "C" void func_0013D52C(MagScene *arg0, float fparg0)
{
    float ipart;
    MagUnk29890Sub *p = (*(MagUnk29890 (*)[3])&arg0->m_map_data)[arg0->m_cam_map_no].m_path[arg0->m_cam_path_no];
    p->m_unk28 = modff(fparg0, &ipart);
    p->m_unk20 = (int)ipart;
}

extern "C" int func_0013D5AC__8MagScenePi(MagScene *arg0, int *arg1)
{
    if (arg1 != 0) {
        arg1[0] = arg0->m_cam_mode;
        arg1[1] = arg0->m_cam_actor;
    }
    return arg0->m_cam_mode;
}


extern "C" void func_0013D5E4(MagScene *self)
{
    if ((unsigned int)(self->m_cam_mode - 3) < 2U && self->m_cam_actor >= 0) {
        if (isAliveModel(&self->m_actor[self->m_cam_actor])) {
            if (self->m_cam_map_no < 0) {
                ror_assert(D_002EE5D0, 0x1DC, "m_cam_map_no >= 0");
            }
            if (self->m_cam_path_no < 0) {
                ror_assert(D_002EE5D0, 0x1DD, "m_cam_path_no >= 0");
            }
            MagCamPathData *ppath = (MagCamPathData *)self->m_map_data[self->m_cam_map_no].m_path[self->m_cam_path_no];
            int numpos = ppath->m_pos_num;
            if (numpos == 1) {
                if (ppath->m_unk02 == 1) {
                    ppath->m_unk03 = (ppath->m_unk03 + 1) & 1;
                    self->m_unk2AD54 = 0;
                    self->m_cam_mode |= 0x10;
                }
            } else {
                DogVector pos;
                pos = self->m_actor[self->m_cam_actor].m_pos;
                pos.m_y -= 120.0f;
                MagCamWork work;
                MagCamWork *pwork = &work;
                func_0013C664(self, *pwork, ppath);
                DogVector delta = pos;
                DogVector *pdelta = &delta;
                pdelta->m_x -= pwork->m_pos.m_x;
                delta.m_w = 0.0f;
                delta.m_y -= work.m_pos.m_y;
                delta.m_z -= work.m_pos.m_z;
                float dist = pwork->m_distance;
                float d = vecDot(&pdelta->m_x, &pwork->m_dir.m_x) / dist;
                float pb = ppath->m_unk28;
                int pa = ppath->m_unk20;
                float t = (float)pa + pb;
                t += d * 2.0f;
                int new_pa;
                float new_pb;
                if (t < 0.0f) {
                    new_pb = 0.0f;
                    new_pa = 0;
                } else if (t > (float)(numpos - 1)) {
                    new_pa = numpos - 1;
                    new_pb = 0.0f;
                } else {
                    float ipart;
                    new_pb = modff(t, &ipart);
                    new_pa = (int)ipart;
                }
                if (new_pa != pa || new_pb != pb) {
                    ppath->m_unk24 = new_pa;
                    ppath->m_unk2C = new_pb;
                    self->m_unk2AD54 = 0;
                    self->m_cam_mode |= 0x10;
                }
            }
        }
    }
}

extern "C" float func_0013D8F8(MagScene *self, MagCamPathData *thePath, const DogVector *thePos, int theFlag)
{
    if (!thePath) {
        ror_assert(D_002EE5D0, 0x238, "thePath");
    }
    int mode = -1;
    {
        int c = thePath->m_unk1C - 'a';
        if (c >= 0 && c < 8) {
            mode = (c >> 2) & 1;
        }
    }
    float maxDist;
    float minDist;
    minDist = self->m_cam_min_dist;
    maxDist = self->m_cam_max_dist;
    {
        int c = thePath->m_unk1D - 'a';
        if (c >= 0 && c < 26) {
            maxDist = (float)(c * 20 + 100);
            minDist = maxDist;
        }
    }
    {
        int c = thePath->m_unk1E - 'a';
        if (c >= 0 && c < 26) {
            float d = (float)(c * 10);
            minDist -= d;
            maxDist += d;
        }
    }
    int numpos = thePath->m_pos_num;
    int isLoop = thePath->m_unk01;
    if (!(numpos > 0 && numpos < 256)) {
        ror_assert(D_002EE5D0, 0x27C, D_002EE5E8);
    }
    DogVector *ppos;
    float distSq;
    if (numpos >= 2) {
        MagCamWork work;
        ppos = thePath->m_pos;
        func_0013C664(self, work, thePath);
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
            float t = (float)thePath->m_unk20 + thePath->m_unk28;
            t += step;
            int na;
            float nb;
            if (isLoop == 0) {
                if (t < 0.0f) {
                    nb = 0.0f;
                    na = 0;
                } else if (t > (float)(numpos - 1)) {
                    na = numpos - 1;
                    nb = 0.0f;
                } else {
                    float ipart;
                    nb = modff(t, &ipart);
                    na = (int)ipart;
                }
            } else {
                float fn = (float)numpos;
                if (t < 0.0f) {
                    t += fn;
                } else if (t >= fn) {
                    t -= fn;
                }
                float ipart;
                nb = modff(t, &ipart);
                na = (int)ipart;
            }
            if (!(na >= 0 && na < 256)) {
                ror_assert(D_002EE5D0, 0x2D1, "na >= 0 && na < 256");
            }
            if (!(na >= 0 && na < numpos)) {
                ror_assert(D_002EE5D0, 0x2D2, "na >= 0 && na < numpos");
            }
            DogVector p1, p2;
            int next = (na + 1) % numpos;
            setVec3(&p1, &ppos[na]);
            setVec3(&p2, &ppos[next]);
            DogVector np;
            vecLerp(&np.m_x, &p1.m_x, &p2.m_x, nb);
            delta = *thePos;
            subVec3(&delta, &np);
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
                thePath->m_unk20 = na;
                thePath->m_unk28 = nb;
                distSq = newLen * newLen;
            } else {
                distSq = len * len;
            }
        }
    } else {
        if (thePath->m_unk02 == 0) {
            ppos = thePath->m_pos;
        } else {
            ppos = &thePath->m_pos[(thePath->m_unk03 & 1) * 4];
        }
        float dx = ppos->m_x - thePos->m_x;
        float dy = ppos->m_y - thePos->m_y;
        float dz = ppos->m_z - thePos->m_z;
        distSq = dx * dx + dy * dy + dz * dz;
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
        float pb = thePath->m_unk28;
        DogVector p1, p2, camPos;
        DogVector *v1 = &ppos[thePath->m_unk20];
        if (pb != 0.0f) {
            setVec3(&p1, v1);
            setVec3(&p2, v1 + 1);
            vecLerp(&camPos.m_x, &p1.m_x, &p2.m_x, pb);
        } else {
            setVec3(&camPos, v1);
        }
        DogModelHit hit;
        hit.m_node = -1;
        float r = func_00133454(self, &hit, &camPos, (DogVector *)thePos, -1);
        if (r >= 0.0f && r <= 1.0f) {
            score -= -1000000.0f;
        }
    }
    return score;
}

// NON_MATCHING: 73/105 differ, 1 reloc differs (size 0x1A4, game 0x1B0), 44 edits
#ifdef NON_MATCHING
extern "C" int func_0013DFE0(MagScene *arg0, MagCamPathData *arg1, const DogVector *arg2, float fparg0)
{
    int n = arg1->m_pos_num;
    if (n < 2) {
        return 0;
    }
    int start = 0;
    if (fparg0 >= 0.0f) {
        if (fparg0 <= 100.0f) {
            return (int)(fparg0 * ((float)n - 1.0f) / 100.0f);
        }
    } else {
        start = 0;
    }
    DogVector *pos = arg1->m_pos;
    int max = n - 1;
    int i = (max < start) ? max : start;
    float bestDist = 1e8f;
    int best = 0;
    if (i < max) {
        DogVector *p = pos + i;
        do {
            DogVector v1;
            v1.m_x = p->m_x;
            DogVector v2;
            v2 = *arg2;
            v1.m_y = p->m_y;
            v1.m_z = p->m_z;
            p++;
            v1.m_w = 0.0f;
            v2.m_x -= v1.m_x;
            v2.m_y -= v1.m_y;
            v2.m_z -= v1.m_z;
            v2.m_w = 0.0f;
            float d = vecLength(&v2.m_x);
            if (d < bestDist && d > 500.0f) {
                bestDist = d;
                best = i;
            }
            i++;
        } while (i < max);
    }
    return best;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscenecamera", func_0013DFE0);
#endif

extern "C" void func_0013E190(MagScene *self, const DogVector *thePos, int theI, float theF, int theMax)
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
    const DogVector *p1 = thePos + theI;
    float z = p1->m_z;
    float y = p1->m_y;
    float x = p1->m_x;
    const DogVector *p2 = thePos + (theI + 1) % theMax;
    if (theF > 0.0f) {
        x += (p2->m_x - x) * theF;
        y += (p2->m_y - y) * theF;
        z += (p2->m_z - z) * theF;
    }
    DogCamera *cam = self->getCamera();
    cam->m_pos.m_x = x;
    cam->m_pos.m_y = y;
    cam->m_pos.m_z = z;
    cam->m_dirty = 1;
}
