#include "ror.h"
#include "include_asm.h"
#include "mag/magscene.h"
#include "mag/magscenecamera.h"
#include "sdk/math.h"
#include "game/gamflags.h"
#include "game/gamman.h"
#include "msg/msgman.h"
#include "unk/0020ED9C.h"
void vecNormalize(float *);
float vecPitch(const float *);
float vecYaw(const float *);


// Keeps theAngle within theMax of theFrom.
#define LIMIT_ANGLE(theAngle, theFrom, theMax) \
    { \
        float d = theAngle - theFrom; \
        if (d < -DOG_PI) { \
            d += DOG_PI2; \
        } \
        if (d >= DOG_PI) { \
            d -= DOG_PI2; \
        } \
        if (d < -theMax) { \
            theAngle = theFrom - theMax; \
        } else if (d > theMax) { \
            theAngle = theFrom + theMax; \
        } \
    }
extern "C" void sceneAimCamera(MagScene *self, const DogVector *theDir, const float *theRot, float theMaxPitch, float theMaxYaw)
{
    DogVector v = *theDir;
    vecNormalize(&v.m_x);
    float a;
    if (theMaxPitch > 0.0f) {
        a = vecPitch(&v.m_x);
        LIMIT_ANGLE(a, theRot[0], theMaxPitch)
    } else {
        a = theRot[0];
    }
    DogCamera *cam = self->getCamera();
    cam->m_rot.m_x = a;
    cam->normalizeRot();
    cam->m_dirty = 1;
    if (theMaxYaw > 0.0f) {
        a = vecYaw(&v.m_x);
        LIMIT_ANGLE(a, theRot[1], theMaxYaw)
    } else {
        a = theRot[1];
    }
    cam = self->getCamera();
    cam->m_rot.m_y = a;
    cam->normalizeRot();
    cam->m_dirty = 1;
}


extern "C" void camCodeToAngles(MagScene *self, int theN, float *theA, float *theB)
{
    if (theN == 0) {
        *theA = *theB = 0.0f;
        return;
    }
    register int n PS2_REG("$2") = theN / 8;
    register float quarterTurn PS2_REG("$f3") = 1.5707963f;
    register float divisor PS2_REG("$f4") = 3.0f;
    *theA = (float)n * quarterTurn / divisor;
    register int scaled PS2_REG("$3") = n * 8;
    n = theN - scaled;
    *theB = (float)n * quarterTurn / 9.0f;
}


extern const char D_002EE5D0[];
extern const char D_002EE768[];
extern const char D_002EE778[];
static inline bool isAliveModel(const DogModel *m)
{
    if (m->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(m->m_i3r_root)) ? (void)0 : ror_assert(D_002EE768, 248, D_002EE778));
    }
    return m->m_i3r_root != __null;
}
extern "C" void sceneAimCamera(MagScene *self, const DogVector *theDir, const float *theRot, float theMaxPitch, float theMaxYaw);
// Updates the scene camera by m_cam_mode: 1 looks at the actor, 3 takes the
// path point nearest to it over every path of the loaded maps, 4 and 5 follow
// the current path (4 moves along it), 6 lets the camera run by itself. Bit
// 0x10: 30 frames of moving to the place m_slideSegIdx/m_slideSegFrac of the path.
extern "C" void sceneUpdateCamera(MagScene *self)
{
    int mode = self->m_cam_mode;
    int mapNo = self->m_cam_map_no;
    int pathNo = self->m_cam_path_no;
    int moving = (mode >> 4) & 1;
    MagCamPathData *ppath;
    int i;
    int sum;
    if (moving) {
        int base = mode & 0xF;
        switch (base) {
        case 3:
        case 4: {
            ppath = self->m_map[mapNo].m_path[pathNo];
            if (ppath->m_pos_num == 1) {
                self->m_cam_mode = base;
                self->m_cam_slide_count = 0;
                return;
            }
            self->m_cam_slide_count++;
            if (isAliveModel(&self->m_actor[self->m_cam_actor])) {
                DogVector pos;
                pos = self->m_actor[self->m_cam_actor].m_pos;
                pos.m_y -= 120.0f;
                ppath = self->m_map[self->m_cam_map_no].m_path[self->m_cam_path_no];
                DogVector *ppos = ppath->getPos();
                sceneUpdateCameraPath(self, ppath, &pos, 0);
                float from = (float)ppath->m_segIdx + ppath->m_segFrac;
                float to = (float)ppath->m_slideSegIdx + ppath->m_slideSegFrac;
                float t = (float)self->m_cam_slide_count / 30.0f;
                float ipart;
                float f = modff(from * (1.0f - t) + to * t, &ipart);
                sceneInterpolateCameraPath(self, ppos, (int)ipart, f, ppath->m_pos_num);
                self->getCamera()->lookAt(pos, 0);
            }
            if (self->m_cam_slide_count >= 30) {
                ppath->m_segIdx = ppath->m_slideSegIdx;
                ppath->m_segFrac = ppath->m_slideSegFrac;
                self->m_cam_slide_count = 0;
                self->m_cam_mode &= 0xF;
            }
            return;
        }
        default:
            ror_assert(D_002EE5D0, 0x485, "0");
            return;
        }
    }
    switch (mode) {
    case 0:
    case 2:
        break;
    case 1:
        if (isAliveModel(&self->m_actor[self->m_cam_actor])) {
            DogVector pos;
            pos = self->m_actor[self->m_cam_actor].m_pos;
            pos.m_y -= 120.0f;
            self->getCamera()->lookAt(pos, 0);
        }
        break;
    case 3:
        sum = 0;
        for (i = 0; i < 4; i++) {
            sum += self->m_map[i].m_path_num;
        }
        if (sum > 0 && isAliveModel(&self->m_actor[self->m_cam_actor])) {
            DogVector pos;
            pos = self->m_actor[self->m_cam_actor].m_pos;
            pos.m_y -= 120.0f;
            int m;
            for (m = 0; m < 4; m++) {
                MagSceneMapModels *map = self->getMap(m);
                for (i = 0; i < map->m_path_num; i++) {
                    ppath = map->m_path[i];
                    float d = sceneUpdateCameraPath(self, ppath, &pos, 0);
                    ppath->m_slideSegFrac = d;
                    if (i == self->m_cam_path_no && m == self->m_cam_map_no) {
                        ppath->m_slideSegFrac = d + 200000.0f;
                    }
                }
            }
#ifdef TARGET_PS2
            static const unsigned int lowest = 0xFFFFFFFF;  // the EE's most negative float
#else
            static const unsigned int lowest = 0xFF7FFFFF;  // elsewhere that one is not a number
#endif
            float best = *(const float *)&lowest;
            int bestPath = -1;
            int bestMap = -1;
            for (m = 0; m < 4; m++) {
                for (i = 0; i < self->m_map[m].m_path_num; i++) {
                    ppath = self->m_map[m].m_path[i];
                    if (best < ppath->m_slideSegFrac) {
                        best = ppath->m_slideSegFrac;
                        bestPath = i;
                        bestMap = m;
                    }
                }
            }
            if (bestPath >= 0) {
                self->m_cam_path_no = bestPath;
                self->m_cam_map_no = bestMap;
            }
            ppath = self->m_map[self->m_cam_map_no].m_path[self->m_cam_path_no];
            sceneInterpolateCameraPath(self, ppath->getPos(), ppath->m_segIdx, ppath->m_segFrac, ppath->m_pos_num);
            self->getCamera()->lookAt(pos, 0);
        }
        break;
    case 4:
        sum = 0;
        for (i = 0; i < 4; i++) {
            sum += self->m_map[i].m_path_num;
        }
        if (sum > 0 && isAliveModel(&self->m_actor[self->m_cam_actor])) {
            DogVector pos;
            pos = self->m_actor[self->m_cam_actor].m_pos;
            pos.m_y -= 120.0f;
            ppath = self->m_map[self->m_cam_map_no].m_path[self->m_cam_path_no];
            if (ppath->m_pos_num == 1 && ppath->m_switchMode == 1) {
                if (ppath->m_pathIdx) {
                    ppath++;
                }
            }
            sceneUpdateCameraPath(self, ppath, &pos, 0);
            sceneInterpolateCameraPath(self, ppath->getPos(), ppath->m_segIdx, ppath->m_segFrac, ppath->m_pos_num);
            if (ppath->m_angleCode == 0) {
                self->getCamera()->lookAt(pos, 0);
            } else {
                float pitch;
                float yaw;
                camCodeToAngles(self, ppath->m_angleCode - 'a', &pitch, &yaw);
                sceneAimCamera(self, &pos, ppath->m_rot, pitch, yaw);
            }
        }
        break;
    case 5:
        sum = 0;
        for (i = 0; i < 4; i++) {
            sum += self->m_map[i].m_path_num;
        }
        if (sum > 0 && isAliveModel(&self->m_actor[self->m_cam_actor])) {
            DogVector pos;
            pos = self->m_actor[self->m_cam_actor].m_pos;
            pos.m_y -= 120.0f;
            ppath = self->m_map[self->m_cam_map_no].m_path[self->m_cam_path_no];
            if (ppath->m_pos_num == 1 && ppath->m_switchMode == 1) {
                if (ppath->m_pathIdx) {
                    ppath++;
                }
            }
            sceneInterpolateCameraPath(self, ppath->getPos(), ppath->m_segIdx, ppath->m_segFrac, ppath->m_pos_num);
            if (ppath->m_angleCode == 0) {
                self->getCamera()->lookAt(pos, 0);
            } else {
                float pitch;
                float yaw;
                camCodeToAngles(self, ppath->m_angleCode - 'a', &pitch, &yaw);
                sceneAimCamera(self, &pos, ppath->m_rot, pitch, yaw);
            }
        }
        break;
    case 6:
        self->getCamera()->update();
        break;
    }
    switch (self->m_cam_mode) {
    case 3:
    case 4:
    case 5: {
        MagCamPathData *p = self->m_map[self->m_cam_map_no].m_path[self->m_cam_path_no];
        if (mapNo != self->m_cam_map_no || pathNo != self->m_cam_path_no) {
            self->getCamera()->m_fov = p->m_fov * DOG_PI / 180.0f;
        } else if (p->m_pos_num == 1 && p->m_switchMode == 1 && moving) {
            self->getCamera()->m_fov = p[p->m_pathIdx & 1].m_fov * DOG_PI / 180.0f;
        }
        break;
    }
    }
}

void MagScene::pauseGame(int theA)
{
    gamPause(&g_gamMan, theA);
}
void MagScene::resumeGame()
{
    gamResume(&g_gamMan, 0);
}
int MagScene::canOpenStartMenu()
{
    int r = 0;
    int mode = *(int *)&m_pc;
    if (mode != 7 && mode != 0x13 && mode != 0xA) {
        r = gamIsMenuAllowed(&g_gamMan) != 0;
    }
    return r;
}
int MagScene::canOpenMap()
{
    return gamCanOpenMap(&g_gamMan);
}
void MagScene::func_0013F130()
{
    g_gamSysWork->m_menuEvt = 0xA;
}
int MagScene::getMenuFadeOutFrames(int theMenuNo)
{
    int flags = ((MagGameFlags *)g_scrMan.m_varBufB)->m_flags;
    if (flags & 0x04000000) {
        return 0;
    }
    if (flags & 0x02000000) {
        return ((GamSysWork *)g_scrMan.m_varBufA)->m_fadeOutLen;
    }
    return 0xF;
}
int MagScene::getMenuFadeInFrames(int theMenuNo)
{
    int flags = ((MagGameFlags *)g_scrMan.m_varBufB)->m_flags;
    if (flags & 0x04000000) {
        return 0;
    }
    if (flags & 0x02000000) {
        return ((GamSysWork *)g_scrMan.m_varBufA)->m_fadeInLen;
    }
    return 0xF;
}
void MagScene::sceneClearCustomMenuFadeFlag()
{
    int *p = &g_magGameBits->m_flags;
    *p &= 0xFDFFFFFF;
}
void MagScene::func_0013F208()
{
}
int MagScene::sceneRunPauseState(int, const int *, int)
{
    BedSubMode *sub = &m_sub_mode;
    int mode = 5;
    sub->push();
    sub->m_step = -1;
    sub->m_mode = mode;
    pauseGame(0x1000A);
    resumeGame();
    sub->pop();
    return 0;
}
int MagScene::openSystemMessage(int theType, const int *theParam, int theA)
{
    char buf[0x400];
    MagMsgReq req;
    register const char *text PS2_REG("$17") = msgGetText(theType);
    if (theParam) {
        for (int i = 0; i < 16; i++) {
            req.m_param[i] = theParam[i];
        }
    }
    req.m_size = 0x400;
    req.m_buf = buf;
    req.m_source = text;
    register char *msg PS2_REG("$17");
    {
        MagMsgWork work[2];
        work[0].msgExpand(&req);
        buf[0x3FF] = 0;
        msg = buf;
    }
    int no = sceneOpenWindow(this, 0x100, 0x100, 0, 100);
    if (no >= 0) {
        sceneSetPageAlpha(this, no, theA);
        sceneClearPage(this, no);
        sceneSetWindowSize(this, no, 0x100, 0x60);
        drawWindowText(no, 0, 0, (int)msg, 0);
        sceneSetWindowPos(this, no, 0x80, 0xE0, 30000);
        sceneSetWindowTexRect(this, no, 0, 0, 0x100, 0x60);
    }
    BedSubMode *sub = &m_sub_mode;
    int mode = 5;
    sub->push();
    sub->m_step = -1;
    sub->m_mode = mode;
    m_sys_msg_window = no;
    pauseGame(0x1000A);
    return no;
}
int MagScene::isWindowOpen(int theNo)
{
    return m_window[theNo] != 0;
}
void MagScene::closeSystemMessage(int theNo)
{
    resumeGame();
    sceneCloseWindow(this, theNo);
    m_sub_mode.pop();
}
