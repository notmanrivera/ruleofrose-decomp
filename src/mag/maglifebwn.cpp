#include "ror.h"
#include "include_asm.h"
#include "mag/maglifebwn.h"
#include "mag/magscene.h"
#include "unk/WrdSrv.h"
extern "C" float atan2f(float, float);
void vecDirToRot(float *theDir, float *theRot);
float vecLength(float *vec);
extern const char *s_bwnSubMotionNames[];
extern const char *s_bwnNeckSubMotionNames[];
struct SctCell;
void vecTurnY(float *theVec, float theAngle);
extern "C" float sceneCollideSphere(MagScene *, DogModelHit *, const float *, float);
extern const char D_002EBB70[];
extern "C" void bwnUpdateNeck(MagLifeBwn *);
extern "C" void bwnReturnToFloor(MagLifeBwn *);
extern int s_bwnFootstepSounds[];
struct MagLifeBwnModeV {
    virtual void vfunc01(MagLifeBwn *);
    virtual void vfunc02(MagLifeBwn *);
    virtual void vfunc03();
    virtual int vfunc04(MagLifeBwn *, int);
};
extern "C" void bwnBlendSubMotion(MagLifeBwn *, int, float);
extern "C" int utlGetDogMaxHp();
extern "C" int utlGetDogHp();
extern "C" void utlSetDogHp(int);
extern "C" int bwnGetHurtLevel(MagLifeBwn *);
extern const char D_002EB208[];
extern "C" float utlGetPlayerRadius();
extern "C" int utlFindHitAt(DogVector *thePos, unsigned int *theOut, float theA);
extern const char D_002EB870[];
extern "C" int utlGetDogHp();
extern "C" int utlGetDogMaxHp();
extern "C" int bwnGoNextMode(MagLifeBwn *self, int theA);
extern "C" void bwnClearMode(MagLifeBwn *self);
extern "C" void stepMotionState(MagLifeBwn *self);
extern "C" void bwnStopNeckMotion(MagLifeBwn *self);
extern "C" void mimuPrintVec(float *);
extern "C" int bwnPathAdvance(MagLifeBwn *, int, float);
struct MagBwnMotions { const char *m[9]; };
extern const MagBwnMotions s_bwnBlendSubMotionTable;
extern const char *s_bwnSubMotionBones[];

extern "C" void MagLifeBwn__vfunc_16(MagLifeBwn *self, int modeNo, int modeArg0, int modeArg1)
{
    int *next = self->m_nextMode;
    next[1] = -1;
    next[0] = modeNo;
    self->m_nextMode[2] = modeArg0;
    self->m_nextMode[3] = modeArg1;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EAFA0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EAFB0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EAFC8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EAFE0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EAFF8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB010);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB028);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB048);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB068);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB088);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB0A0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB0C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB0D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB0F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB108);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB120);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB138);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB150);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB168);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB180);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB198);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB1B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB1D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB1E0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB1F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB200);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB208);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB210);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB218);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB220);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB228);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB230);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB238);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB248);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB250);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB260);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB270);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB278);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB288);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB298);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB2A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB2B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB2C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB2C8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB2D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB2D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB2E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB2F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB308);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB310);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB318);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB328);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB338);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB340);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB348);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB358);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB368);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB378);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB388);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB390);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB398);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB3A0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB3A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB3B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB3C8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB3D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB3E0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB3F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB3F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB408);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB418);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB428);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB438);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB448);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB458);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB468);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB478);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB488);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB498);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB4A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB4B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB4C8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB4D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB4E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB4F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB500);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB508);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB510);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB520);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB530);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB540);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB550);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB560);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB570);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB580);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB590);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB598);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB5A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB5B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB5C8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB5D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB5E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB5F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB608);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB618);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB620);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB630);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB640);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB650);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB660);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB670);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB680);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB690);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB6A0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB6A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB6B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB6C8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB6D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB6E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB6F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB708);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB718);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB728);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB738);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB748);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB758);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB770);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB778);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB788);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB798);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB7A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB7B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB7C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB7D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB7E0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB7F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB800);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB810);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB820);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB830);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB840);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB848);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB858);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB860);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB870);

extern "C" int bwnSetMode(MagLifeBwn *self, int theMode, int modeArg0, int modeArg1)
{
    int changed;

    if (theMode < 0) {
        ror_assert(D_002EB870, 0x10E, "theMode >= 0");
    }
    if ((self->m_no != theMode) || (changed = 0, (theMode == 0))) {
        self->vfunc16(theMode, modeArg0, modeArg1);
        bwnGoNextMode(self, 0);
        changed = 1;
    }
    return changed;
}


float vecDist(const float *, const float *);
extern "C" int sctLayerSearchPath(SctLayer *, SctPathReq *);
extern "C" int sctLayerIsLineClear(SctLayer *, const float *, const float *, float);
extern "C" double fabs(double);
static inline float bwnAbs(float inVal)
{
    return (float)fabs(inVal);
}

static inline int sctSearchPath(SctMap *map, SctPathReq *req)
{
    return sctLayerSearchPath(&map->m_layers[req->m_index], req);
}
extern "C" int bwnMakePath(MagLifeBwn *self, MagBwnVec4 *goalPos)
{
    mimuPrintVec(&goalPos->x);
    if (self->m_no == 6) {
        bwnClearMode(self);
    }
    DogVector curPos;
    self->getPosOfActor(&curPos);
    self->m_goalDist = vecDist(&curPos.m_x, &goalPos->x);
    sctMapFindCells(self->m_scene->getSctMap(), (float *)goalPos, self->m_endCells, 0, 100.0f, 0.0f);
    if (self->m_endCells[0] == 0) {
        return -3;
    }

    SctCell **nowsct = (SctCell **)self->getSector();
    if (nowsct == 0) {
        ror_assert(D_002EB870, 0x152, "nowsct");
    }
    if (nowsct != 0 && *nowsct == 0) {
        return -2;
    }
    SctPathReq req;
    req.m_startCells = nowsct;
    req.m_endCells = self->m_endCells;
    req.m_outPath = &self->m_search_path;
    req.m_index = 0;
    int found = sctSearchPath(self->m_scene->getSctMap(), &req);
    if (found) {
        for (int i = 0; i < req.m_outPath->m_num; i++) {
        }
    }
    if (!found) {
        return -1;
    }

    if (self->m_search_path.m_num <= 0) {
        ror_assert(D_002EB870, 0x190, "m_search_path.m_num > 0");
    }

    if (self->m_search_path.m_cells[self->m_search_path.m_num - 1] == self->m_endCells[0]) {
        self->m_pathReachesGoal = 1;
    } else {
        self->m_pathReachesGoal = 0;
    }

    self->getPosOfActor((DogVector *)self->m_pathPoints);
    for (int i = 1; i < self->m_search_path.m_num; i++) {
        float *dst = self->m_pathPoints[i];
        dst[0] = self->m_search_path.m_cells[i]->m_center[0];
        dst[1] = self->m_search_path.m_cells[i]->m_center[1];
        dst[2] = self->m_search_path.m_cells[i]->m_center[2];
    }

    if (self->m_pathReachesGoal != 0) {
        *(DogVector *)self->m_pathPoints[self->m_search_path.m_num - 1] = *(DogVector *)goalPos;
        self->m_pathPoints[self->m_search_path.m_num - 1][3] = 0.0f;
    } else {
        if (self->m_search_path.m_num >= 2) {
            self->m_pathPoints[self->m_search_path.m_num][0] =
                2.0f * self->m_pathPoints[self->m_search_path.m_num - 1][0] -
                self->m_pathPoints[self->m_search_path.m_num - 2][0];
            self->m_pathPoints[self->m_search_path.m_num][1] =
                2.0f * self->m_pathPoints[self->m_search_path.m_num - 1][1] -
                self->m_pathPoints[self->m_search_path.m_num - 2][1];
            self->m_pathPoints[self->m_search_path.m_num][2] =
                2.0f * self->m_pathPoints[self->m_search_path.m_num - 1][2] -
                self->m_pathPoints[self->m_search_path.m_num - 2][2];
            self->m_pathPoints[self->m_search_path.m_num][3] = 0.0f;
        } else {
            if (sctLayerIsLineClear(&self->m_scene->getSctMap()->m_layers[0], &curPos.m_x, &goalPos->x, 40.0f) != 0) {
                *(DogVector *)self->m_pathPoints[self->m_search_path.m_num] = *(DogVector *)goalPos;
                self->m_pathPoints[self->m_search_path.m_num][3] = 0.0f;
            } else {
                return -100;
            }
        }
        self->m_search_path.m_num++;
    }

    for (int i = 0; i < self->m_search_path.m_num - 1; i++) {
        self->m_pathPoints[i][3] = vecDist(&self->m_pathPoints[i][0], &self->m_pathPoints[i + 1][0]);
        float *rect = self->m_search_path.m_cells[i]->m_rect;
        float deltaX = bwnAbs(rect[0] - rect[2]);
        float deltaZ = bwnAbs(rect[1] - rect[3]);
        self->m_cellWidths[i] = (deltaX < deltaZ) ? deltaX : deltaZ;
    }

    self->m_modeDone = 0;
    self->m_num_search_line = self->m_search_path.m_num;
    self->m_pathPos = bwnPathAdvance(self, 0, 150.0f);
    return self->m_pathReachesGoal == 0;
}

extern "C" int bwnCheckWall(MagLifeBwn *self, DogVector *outDir, const DogVector *offset, float theSize)
{
    ((self->m_actor) ? (void)0 : ror_assert(D_002EB870, 0x1F6, "m_actor"));
    int node = self->m_actor->getNodeIndexByName("b_ch1");
    DogVector pos;
    self->m_actor->vfunc18(pos, node);
    if (offset) {
        pos.m_x += offset->m_x;
        pos.m_y += offset->m_y;
        pos.m_z += offset->m_z;
        pos.m_w = 1.0f;
    }
    ((self->m_scene) ? (void)0 : ror_assert(D_002EB870, 0x202, "m_scene"));
    ((theSize > 0.0f) ? (void)0 : ror_assert(D_002EB870, 0x204, "theSize > 0.0f"));

    DogModelHit hit;
    if (sceneCollideSphere(self->m_scene, &hit, &pos.m_x, theSize) <= 0.0f) {
        return 1;
    }
    if (hit.m_normal.m_y >= -0.1f && hit.m_normal.m_y < 0.1f) {
        float angle = self->m_actor->getCurRotY();
        DogVector dir(0.0f, 0.0f, -1.0f, 1.0f);
        vecTurnY(&dir.m_x, angle);
        *outDir = dir;
    } else {
        outDir->set(0.0f, 0.0f, 0.0f);
    }
    return 0;
}

extern "C" unsigned int bwnFindHitAt(MagLifeBwn *, const DogVector *);
extern "C" int bwnMoveByMotion(MagLifeBwn *self)
{
    int motState = self->getMotionState();
    if (motState != 0x43 && motState != 0x69 && motState != 0x6B) {
        DogVector dir;
        if (bwnCheckWall(self, &dir, 0, 10.0f) == 0) {
            DogVector pos;
            DogVector *pPos = &pos;
            SctCell *cells[4];
            DogActor *actor = self->m_actor;
            pPos->m_x = actor->m_pos.m_x + dir.m_x;
            pos.m_y = actor->m_pos.m_y + dir.m_y;
            pos.m_z = actor->m_pos.m_z + dir.m_z;
            int *src = self->m_sctPos;
            SctCell **dst = cells;
            int cellCopyIdx = 3;
            do {
                *dst++ = (SctCell *)*src++;
                cellCopyIdx--;
            } while (cellCopyIdx != -1);
            sctMapFindCells(self->m_scene->getSctMap(), (float *)pPos, cells, self->m_sctPos[0] != 0, 100.0f, 0.0f);
            if (cells[0] != 0 && bwnFindHitAt(self, &dir) == 0) {
                DogActor *actor2 = self->m_actor;
                DogVector *actorPos = &actor2->m_pos;
                actorPos->m_x += dir.m_x;
                actorPos->m_y += dir.m_y;
                actorPos->m_z += dir.m_z;
                actorPos->m_w = 1.0f;
                actor2->m_dirty = 1;
                self->adjustGroundHeight();
                self->m_sctPos[0] = 0;
            }
            self->m_moveResult = cellCopyIdx;
            return -1;
        }
    }

    DogVector dir;
    float moveY = 0.0f;
    float turn = 0.0f;
    if (self->m_actor->getBlendStep() < 0) {
        float frame = self->m_actor->getMotionFrame();
        if (frame >= 0.0f) {
            DogVector absVec;
            self->m_actor->getAuxMove(frame * 2.0f, (frame + 1.0f) * 2.0f, dir, &turn, &absVec);
            moveY = absVec.m_y;
        }
    }
    dir.m_w = 1.0f;
    vecTurnY(&dir.m_x, self->m_actor->m_rot.m_y);

    DogVector pos;
    DogVector *pPos = &pos;
    SctCell *cells[4];
    DogActor *actor = self->m_actor;
    pPos->m_x = actor->m_pos.m_x + dir.m_x;
    pos.m_y = actor->m_pos.m_y + dir.m_y;
    pos.m_z = actor->m_pos.m_z + dir.m_z;
    SctCell **dst = cells;
    int cellCopyIdx = 3;
    int *src = self->m_sctPos;
    do {
        *dst++ = (SctCell *)*src++;
        cellCopyIdx--;
    } while (cellCopyIdx != -1);
    sctMapFindCells(self->m_scene->getSctMap(), (float *)pPos, cells, self->m_sctPos[0] != 0, 100.0f, 0.0f);

    if (cells[0] != 0) {
        if (bwnFindHitAt(self, &dir) != 0) {
            self->m_moveResult = -2;
            return -2;
        }
        self->m_actor->moveBy(dir, moveY, turn);
        self->adjustGroundHeight();
        int *sctDst = self->m_sctPos;
        SctCell **sctSrc = cells;
        int saveIdx = 3;
        do {
            *sctDst++ = (int)*sctSrc++;
            saveIdx--;
        } while (saveIdx != -1);
        self->m_moveResult = 1;
    } else {
        DogVector zero;
        self->m_actor->moveBy(zero, moveY, turn);
        mimuPrintVec(&dir.m_x);
        self->m_moveResult = -3;
    }
    return self->m_moveResult;
}

extern "C" unsigned int bwnFindHitAt(MagLifeBwn *self, const DogVector *offset)
{
    DogVector pos;
    unsigned int oid;
    DogActor *actor = self->m_actor;
    pos.m_x = actor->m_pos.m_x + offset->m_x;
    pos.m_y = actor->m_pos.m_y + offset->m_y;
    pos.m_z = actor->m_pos.m_z + offset->m_z;
    int hitResult = utlFindHitAt(&pos, &oid, utlGetPlayerRadius());
    if (hitResult != 0) {
        return (((oid >> 23) & 0x1F) == 2) ? oid : 0;
    }
    return hitResult;
}

extern "C" int bwnPathAdvance(MagLifeBwn *self, int thePosIndex, float theDist)
{
    int posidx = thePosIndex;
    float dist = theDist;

    if (posidx < 0 || posidx > ((self->m_num_search_line - 1) << 16)) {
        ror_assert(D_002EB870, 0x2E3, "0 <= thePosIndex && thePosIndex <= ((m_num_search_line-1)<<16)");
    }

    do {
        if (!(0 <= posidx && posidx <= ((self->m_num_search_line - 1) << 16))) {
            ror_assert(D_002EB870, 0x2E8, "0 <= posidx && posidx <= ((m_num_search_line-1)<<16)");
        }
        int maxIdx = (self->m_num_search_line - 1) << 16;
        if (posidx >= maxIdx) {
            posidx = maxIdx;
            break;
        } else {
            unsigned int idx = (unsigned int)posidx >> 16;
            float len = self->m_pathPoints[idx][3];
            float rem = len * (float)(0x10000 - (posidx & 0xFFFF)) * (1.0f / 65536.0f);
            if (rem <= dist) {
                dist -= rem;
                posidx = (idx + 1) << 16;
            } else {
                posidx += (int)((dist * 65536.0f) / len);
                dist = 0.0f;
            }
        }
    } while (dist > 0.0f);

    return posidx;
}

void vecLerp(float *theOut, const float *vecA, const float *vecB, float lerpT);
float vecYaw(const float *vec);
static inline void subVec(DogVector &lhs, const DogVector &rhs)
{
    lhs.m_x -= rhs.m_x;
    lhs.m_y -= rhs.m_y;
    lhs.m_z -= rhs.m_z;
    lhs.m_w = 1.0f;
}
// The point of the path at thePosIndex (16.16 fixed point: point index, fraction).
static inline void scaleVec(DogVector &dstVec, float scale)
{
    dstVec.m_x *= scale;
    dstVec.m_y *= scale;
    dstVec.m_z *= scale;
    dstVec.m_w = 1.0f;
}

extern const short s_bwnTurnableStates[4];
extern const short s_bwnTurnMotionStates[4][2];
float vecLength(float *vec);
float vecDot(float *vecA, float *vecB);
void vecNormalize(float *vec);
void vecCross(float *theOut, float *vecA, float *vecB);
extern "C" void bwnFollowPath(MagLifeBwn *self)
{
    if (self->m_modeDone != 0) {
        return;
    }
    DogVector move;
    float moveY = 0.0f;
    float turn = 0.0f;
    if (self->m_actor->getBlendStep() >= 0) {
        return;
    }
    float frame = self->m_actor->getMotionFrame();
    if (frame >= 0.0f) {
        DogVector absVec;
        self->m_actor->getAuxMove(frame * 2.0f, (frame + 1.0f) * 2.0f, move, &turn, &absVec);
        moveY = absVec.m_y;
    }
    move.m_w = 1.0f;
    float dist = vecLength(&move.m_x);
    unsigned int next = bwnPathAdvance(self, self->m_pathPos, dist);

    int dirIdx = (next >> 16) & 0xFFFF;
    register int dirFrac PS2_REG("$5") = next & 0xFFFF;
    DogVector dir;
    if (dirFrac != 0) {
        vecLerp(&dir.m_x, self->m_pathPoints[dirIdx], self->m_pathPoints[dirIdx + 1], (float)dirFrac * (1.0f / 65536.0f));
    } else {
        dir = *(DogVector *)self->m_pathPoints[dirIdx];
    }
    DogVector pos = self->m_actor->m_pos;
    subVec(dir, pos);
    if (dir.m_y >= -10.0f && dir.m_y <= 10.0f) {
        dir.m_y = 0.0f;
    }
    float len = vecLength(&dir.m_x);
    if (len > dist) {
        scaleVec(dir, dist / len);
    } else {
        self->m_modeDone = 1;
    }
    float yaw = vecYaw(&dir.m_x);
    if (bwnFindHitAt(self, &dir) != 0) {
        self->m_moveResult = 0;
        return;
    }
    int motState = self->getMotionState();
    if (motState != 0x43 && motState != 0x69 && motState != 0x6B) {
        DogVector hit;
        if (bwnCheckWall(self, &hit, &dir, 10.0f) == 0) {
            self->m_moveResult = 0;
            return;
        }
    }
    self->m_actor->moveByAndTurn(dir, moveY, yaw);
    self->adjustGroundHeight();
    DogVector now = self->m_actor->m_pos;
    sctMapFindCells(self->m_scene->getSctMap(), &now.m_x, (SctCell **)self->m_sctPos, self->m_sctPos[0] != 0, 100.0f, 0.0f);

    int cur = self->m_pathPos;
    float width = self->m_cellWidths[cur >> 16];
    if (len > width * 1.5f) {
        self->m_pathPos = bwnPathAdvance(self, cur, dist * 0.5f);
    } else if (len < width) {
        self->m_pathPos = bwnPathAdvance(self, cur, dist * 2.0f);
    } else {
        self->m_pathPos = next;
    }
    self->m_moveResult = 1;
    if (self->m_actor->isBlending() != 0) {
        return;
    }

    int i;
    for (i = 0; i < 4; i++) {
        if (s_bwnTurnableStates[i] == motState) {
            break;
        }
    }
    if (i < 4) {
        mimuPrintVec(&pos.m_x);
    int fromIdx = (cur >> 16) & 0xFFFF;
    int fromFrac = cur & 0xFFFF;
    DogVector from;
    if (fromFrac != 0) {
        vecLerp(&from.m_x, self->m_pathPoints[fromIdx], self->m_pathPoints[fromIdx + 1], (float)fromFrac * (1.0f / 65536.0f));
    } else {
        from = *(DogVector *)self->m_pathPoints[fromIdx];
    }
        mimuPrintVec(&from.m_x);
        subVec(from, pos);
    int toIdx = (self->m_pathPos >> 16) & 0xFFFF;
    register int toFrac PS2_REG("$5") = self->m_pathPos & 0xFFFF;
    DogVector toPos;
    if (toFrac != 0) {
        vecLerp(&toPos.m_x, self->m_pathPoints[toIdx], self->m_pathPoints[toIdx + 1], (float)toFrac * (1.0f / 65536.0f));
    } else {
        toPos = *(DogVector *)self->m_pathPoints[toIdx];
    }
        mimuPrintVec(&toPos.m_x);
        subVec(toPos, pos);
        DogVector diff = toPos;
        subVec(diff, from);
        vecNormalize(&from.m_x);
        vecNormalize(&toPos.m_x);
        vecNormalize(&diff.m_x);
        vecDot(&from.m_x, &toPos.m_x);
        float cosine = vecDot(&diff.m_x, &from.m_x);
        if (cosine != 0.0f) {
            DogVector cross;
            vecCross(&cross.m_x, &from.m_x, &diff.m_x);
            int side = cross.m_y > 0.0f ? 1 : 0;
            int step;
            if (cosine < 0.3f) {
                step = 2;
            } else if (cosine < 0.5f) {
                step = 1;
            } else if (cosine < 0.7f) {
                step = 0;
            } else {
                return;
            }
            self->changeMotionState(s_bwnTurnMotionStates[i][side] + step, -1);
        }
    }
}

extern "C" int message__10MagLifeBwniiPv(MagLifeBwn *self, int modeNo, int modeArg0, void *modeArg1)
{
    if (self->m_actor != 0)
    {
        if ((unsigned int)modeNo < 0xAU)
        {
            if (self->m_nextMode[0] >= 0)
            {
                if (self->m_nextMode[0] == modeNo)
                {
                    return -2;
                }
            }
            if (bwnSetMode(self, modeNo, modeArg0, (int)modeArg1) == 0) {
                return -1;
            }
        }
        return 0;
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", s_bwnTurnableStates);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", s_bwnTurnMotionStates);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB998);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB9A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB9B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB9C8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB9D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB9E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EB9F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBA08);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", s_bwnBlendSubMotionTable);

extern "C" void bwnBlendSubMotion(MagLifeBwn *self, int theMotion, float theRatio)
{
    MagBwnMotions motions = s_bwnBlendSubMotionTable;
    DogActor *actor = self->m_actor;
    if (actor == 0) {
        return;
    }
    if (theMotion >= 0) {
        if (theRatio == 0.0f)
        {
            if (actor->m_motion_now.m_sub[0].m_no < 0) {
                return;
            }
            if (actor->getMotionIDByName(motions.m[theMotion]) == self->m_actor->m_motion_now.m_sub[0].m_no) {
                self->m_actor->setSubMotionBlend(0, theRatio, 0x14);
                return;
            }
            self->m_actor->playSubMotionByName(0, motions.m[theMotion], s_bwnSubMotionBones);
            self->m_actor->setSubMotionBlend(0, theRatio, 0x14);
        }
        else
        {
            if (!(0 <= theMotion && theMotion < (int)(sizeof(motions) / sizeof(motions.m[0])))) {
                ror_assert(D_002EB870, 0x467, "0 <= theMotion && theMotion < (int)(sizeof(motions)/sizeof(motions[0]))");
            }
            if (self->m_actor->getMotionIDByName(motions.m[theMotion]) == self->m_actor->m_motion_now.m_sub[0].m_no) {
                self->m_actor->setSubMotionRatio(0, theRatio);
                return;
            }
            self->m_actor->playSubMotionByName(0, motions.m[theMotion], s_bwnSubMotionBones);
            self->m_actor->setSubMotionBlend(0, theRatio, 0x14);
        }
    } else {
        if (actor->m_motion_now.m_sub[0].m_no >= 0) {
            actor->playSubMotionByID(0, -1, 0);
        }
    }
}

extern "C" void bwnStopNeckMotion(MagLifeBwn *self)
{
    self->m_actor->playSubMotionByID(0, -1, 0);
}


extern "C" void bwnUpdateNeck(MagLifeBwn *self)
{
    float weight = 0.0f;
    int sitMode = self->m_sitMode;
    int motionIdx = -1;
    if (sitMode > 0) {
        if (sitMode == 1) {
            DogActor *actor = self->m_actor;
            int cur = actor->m_motion_now.m_sub[0].m_no;
            if (cur < 0 || cur != actor->getMotionNoByName(s_bwnNeckSubMotionNames[0])) {
                self->m_actor->playSubMotionByName(0, s_bwnNeckSubMotionNames[0], s_bwnSubMotionBones);
            }
            return;
        }
        if (self->m_isDirty) {
            self->m_isDirty = 0;
            float yaw = self->getActorRotY();
            DogVector pos;
            self->getPosOfActor(&pos);
            DogVector ofs(0.0f, -60.0f, 80.0f, 1.0f);
            DogVector *pOfs = &ofs;
            vecTurnY(&pOfs->m_x, yaw);
            pos.m_x += pOfs->m_x;
            pos.m_y += pOfs->m_y;
            pos.m_z += pOfs->m_z;
            pos.m_w = 1.0f;
            *pOfs = *(DogVector *)&self->m_targetPos;
            pOfs->m_x -= pos.m_x;
            pOfs->m_y -= pos.m_y;
            pOfs->m_z -= pos.m_z;
            pOfs->m_w = 1.0f;
            DogVector rot;
            vecTurnY(&ofs.m_x, -yaw);
            vecDirToRot(&ofs.m_x, &rot.m_x);
            if (!(rot.m_y <= -1.5707963f) && !(rot.m_y >= 1.5707963f) && !(rot.m_x <= -1.5707963f) && !(rot.m_x >= 1.5707963f)) {
                int angleBucket = (int)((atan2f(rot.m_x, rot.m_y) + 3.534292f) / 0.78539815f);
                angleBucket &= 7;
                if ((unsigned int)angleBucket >= 8) {
                    ror_assert(D_002EB870, 0x4DF, "v >= 0 && v < 8");
                }
                motionIdx = angleBucket;
                weight = vecLength(&rot.m_x) / 2.3561943f;
                if (weight > 1.0f) {
                    weight = 1.0f;
                }
            }
        } else {
            motionIdx = -2;
        }
    }

    if (motionIdx >= -1) {
        self->m_subMotionIdx = motionIdx;
        self->m_subMotionRatio = weight;
    }

    DogActor *actor = self->m_actor;
    int cur = actor->m_motion_now.m_sub[0].m_no;
    if (cur >= 0) {
        actor->getSubMotionRatio(0);
        int idx = self->m_subMotionIdx;
        if (idx >= 0) {
            if (cur != self->m_actor->getMotionNoByName(s_bwnSubMotionNames[idx])) {
                self->m_actor->playSubMotionByName(0, s_bwnSubMotionNames[self->m_subMotionIdx], s_bwnSubMotionBones);
                self->m_actor->setSubMotionBlend(0, self->m_subMotionRatio, 0xF);
            } else {
                self->m_actor->setSubMotionRatio(0, self->m_subMotionRatio);
            }
        } else {
            float curRatio = self->m_actor->getSubMotionRatio(0);
            if (curRatio == 0.0f) {
                bwnStopNeckMotion(self);
            } else {
                curRatio -= 0.1f;
                if (curRatio < 0.0f) {
                    curRatio = 0.0f;
                }
                self->m_actor->setSubMotionRatio(0, curRatio);
            }
        }
    } else {
        if (self->m_subMotionIdx >= 0) {
            actor->playSubMotionByName(0, s_bwnSubMotionNames[self->m_subMotionIdx], s_bwnSubMotionBones);
            self->m_actor->setSubMotionBlend(0, self->m_subMotionRatio, 0xF);
        }
    }
}

extern "C" void bwnUpdateLimp(MagLifeBwn *self)
{
    int mode = self->m_hurtLevel;
    const char *nodes[] = {
        "Bip01 L Clavicle",
        "Bip01 L UpperArm",
        "Bip01 L Forearm",
        "Bip01 L Hand",
        "Bip01 L Finger0",
        0,
    };
    if (mode == 3) {
        if (self->m_actor->m_motion_now.m_sub[1].m_no < 0) {
            self->m_actor->playSubMotionByName(1, "w_blend_wait", nodes);
        }
    } else if (self->m_actor->m_motion_now.m_sub[1].m_no >= 0) {
        self->m_actor->playSubMotionByID(1, -1, nodes);
    }
}

extern "C" void bwnStopLimp(MagLifeBwn *self)
{
    self->m_actor->playSubMotionByID(1, -1, 0);
}


extern "C" void live__10MagLifeBwn(MagLifeBwn *self)
{
    if (self->m_actor == 0) {
        return;
    }
    if (self->m_paused != 0) {
        bwnUpdateNeck(self);
        return;
    }
    self->m_prevHurtLevel = self->m_hurtLevel;
    self->m_frame++;
    self->m_hurtLevel = bwnGetHurtLevel(self);
    self->playFootstep(s_bwnFootstepSounds);
    bwnUpdateNeck(self);
    if (self->m_mode == 0) {
        bwnSetMode(self, 2, 0, 0);
    }
    if (bwnGoNextMode(self, 1) == 0) {
        if (self->m_mode != 0) {
            ((MagLifeBwnModeV *)self->m_mode)->vfunc02(self);
        }
        if (self->m_moveResult > 0) {
            self->m_stuckTime = 0;
        } else {
            self->m_moveResult = 1;
            self->m_stuckTime++;
        }
    }
    bwnReturnToFloor(self);
}

extern "C" void reset4MapJump__10MagLifeBwn(MagLifeBwn *self)
{
    self->MagLifeControlChara::reset4MapJump();
    self->message(0, 0, 0);
    self->clearMotionState();
    bwnBlendSubMotion(self, -1, 0.0f);
    self->m_stuckTime = 0;
    self->m_recoverStep = -1;
    int maxHp = utlGetDogMaxHp() / 5;
    int curHp = utlGetDogHp();
    if (curHp < maxHp) {
        curHp += maxHp / 4;
        if (curHp > maxHp) {
            curHp = maxHp;
        }
        utlSetDogHp(curHp + 1);
    }
    self->m_hurtLevel = bwnGetHurtLevel(self);
}

extern "C" void bwnAimAtPath(MagLifeBwn *self)
{
    DogVector pos;
    unsigned int pathPos = self->m_pathPos;
    unsigned int idx = pathPos >> 16;
    int frac = pathPos & 0xFFFF;
    if (frac != 0) {
        vecLerp(&pos.m_x, self->m_pathPoints[idx], self->m_pathPoints[idx + 1],
                (float)frac * (1.0f / 65536.0f));
    } else {
        pos = *(DogVector *)self->m_pathPoints[idx];
    }

    DogVector actorPos = self->m_actor->m_pos;
    subVec(pos, actorPos);
    self->m_aimYaw = vecYaw(&pos.m_x);
    self->m_turnActive = 0;
}

extern "C" int bwnTurnToAim(MagLifeBwn *self)
{
    if (bwnMoveByMotion(self) == -1) {
        self->changeMotionState(2, -1);
        return -1;
    }

    float diff = self->m_aimYaw - self->getActorRotY();
    if (diff < -DOG_PI) {
        diff += DOG_PI2;
    } else if (diff >= DOG_PI) {
        diff -= DOG_PI2;
    }

    if (-0.15707964f < diff && diff < 0.15707964f) {
        return 1;
    }

    if (self->m_turnActive == 0) {
        int mot;
        if (-1.0471976f < diff && diff < 0.0f) {
            mot = 0x2B;
        } else if (-2.0943952f < diff && diff < 0.0f) {
            mot = 0x2C;
        } else if (diff < 0.0f) {
            mot = 0x2D;
        } else if (0.0f < diff && diff < 1.0471976f) {
            mot = 0x2E;
        } else if (0.0f < diff && diff < 2.0943952f) {
            mot = 0x2F;
        } else {
            mot = 0x30;
        }
        self->changeMotionState(mot, -1);
        self->m_turnActive = 1;
    } else if (self->isMotionEnded() != 0) {
        self->m_turnActive = 0;
    }

    return 0;
}

extern "C" int bwnGetHurtLevel(MagLifeBwn *)
{
    float hpRatio;
    int curHp;
    int hurtLevel;

    curHp = utlGetDogHp();
    hpRatio = (float) curHp / (float) utlGetDogMaxHp();
    hurtLevel = 4;
    if (!(hpRatio <= 0.0f)) {
        hurtLevel = 3;
        if (!(hpRatio < 0.19999999180436134f)) {
            hurtLevel = 2;
            if (!(hpRatio < 0.3999999836087227f)) {
                hurtLevel = 1;
                if (!(hpRatio < 0.7999999672174454f)) {
                    hurtLevel = 0;
                }
            }
        }
    }
    return hurtLevel;
}

extern "C" void bwnReturnToFloor(MagLifeBwn *self)
{
    DogVector pos = self->m_actor->m_pos;
    if (self->m_recoverStep < 0) {
        sctMapFindCells(self->m_scene->getSctMap(), (float *)&pos, (SctCell **)self->m_sctPos, 0, 100.0f, 0.0f);
        self->m_recoverStep = 0;
    }

    int recoverStep = self->m_recoverStep;
    if (recoverStep == 0 && self->m_sctPos[0] != 0) {
        return;
    }

    int passIdx = recoverStep >> 16;
    int stepIdx = recoverStep & 0xFFFF;
    if (passIdx == 0) {
        int dir = recoverStep & 3;
        int step = stepIdx >> 2;
        DogVector ofs;
        DogVector *pOfs = &ofs;
        switch (dir) {
        case 0:
            pOfs->set((float)step, 0.0f, 0.0f);
            break;
        case 1:
            pOfs->set((float)-step, 0.0f, 0.0f);
            break;
        case 2:
            pOfs->set(0.0f, 0.0f, (float)step);
            break;
        case 3:
            pOfs->set(0.0f, 0.0f, (float)-step);
            break;
        }
        float ofsX = pOfs->m_x;
        float ofsY = ofs.m_y;
        float ofsZ = ofs.m_z;
        float posX = pos.m_x;
        float posY = pos.m_y;
        float posZ = pos.m_z;
        posX += ofsX;
        posZ += ofsZ;
        posY += ofsY;
        pos.set(posX, posY, posZ);

        SctCell *cell;
        sctMapFindCells(self->m_scene->getSctMap(), (float *)&pos, &cell, 0, 100.0f, 0.0f);
        if (cell == 0) {
            self->m_recoverStep++;
        } else {
            self->m_recoverStep = (dir + 1) << 16;
        }
    } else if (passIdx < 5) {
        sctMapFindCells(self->m_scene->getSctMap(), (float *)&pos, (SctCell **)self->m_sctPos, 0, 100.0f, 0.0f);
        if (self->m_sctPos[0] != 0) {
            self->m_recoverStep = 0;
        } else {
            DogVector ofs;
            DogVector *pOfs = &ofs;
            switch (passIdx) {
            case 1:
                pOfs->set(1.0f, 0.0f, 0.0f);
                break;
            case 2:
                pOfs->set(-1.0f, 0.0f, 0.0f);
                break;
            case 3:
                pOfs->set(0.0f, 0.0f, 1.0f);
                break;
            case 4:
                pOfs->set(0.0f, 0.0f, -1.0f);
                break;
            }
            DogActor *actor = self->m_actor;
            DogVector *actorPos = &actor->m_pos;
            actorPos->m_x += pOfs->m_x;
            actorPos->m_y += ofs.m_y;
            actorPos->m_z += ofs.m_z;
            actorPos->m_w = 1.0f;
            actor->m_dirty = 1;
            self->m_recoverStep++;
            if (stepIdx >= 100) {
                self->m_recoverStep = 0x50000;
            }
        }
    } else if (passIdx != 5) {
        ror_assert(D_002EB870, 0x767, D_002EBB70);
    }
}

extern "C" void setActor__10MagLifeBwnP8DogActorii(MagLifeBwn *self, DogActor *theActor, int theA, int theB)
{
    self->m_ctrlMode = theB;
    self->m_unk50 = theA;
    self->m_actor = theActor;
    if (!theActor) {
        bwnStopNeckMotion(self);
    }
}


INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", s_bwnFootstepSounds);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBB70);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBB78);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBB80);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBB88);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBB90);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBB98);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBBA0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBBA8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBBB0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBBB8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBBC0);

extern "C" int bwnGoNextMode(MagLifeBwn *self, int theA)
{
    int *next = self->m_nextMode;
    int mode = next[0];
    if (mode < 0) {
        return 0;
    }

    int canLeave = 1;
    if (self->m_mode != 0) {
        canLeave = ((MagLifeBwnModeV *)self->m_mode)->vfunc04(self, theA);
    }
    if (canLeave == 0 && mode != 0) {
        return 1;
    }

    if (self->m_no != 0) {
        *(long long *)&self->m_last0 = *(long long *)&self->m_no;
        *(long long *)&self->m_last2 = *(long long *)&self->m_data;
    }
    *(long long *)&self->m_no = *(long long *)next;
    *(long long *)&self->m_data = *(long long *)&self->m_nextMode[2];
    next[1] = -1;
    next[0] = -1;

    switch (self->m_no) {
    case 0:
        self->m_mode = &self->m_modeNull;
        break;
    case 1:
        self->m_mode = &self->m_modeOne;
        break;
    case 2:
        self->m_mode = &self->m_modeWait;
        break;
    case 3:
        self->m_mode = &self->m_modeSit;
        break;
    case 4:
        self->m_mode = &self->m_modeFuse;
        break;
    case 5:
        self->m_mode = &self->m_modeMove;
        break;
    case 6:
        self->m_mode = &self->m_modePath;
        break;
    case 7:
        self->m_mode = &self->m_modeTurn;
        break;
    case 8:
        self->m_mode = &self->m_modeRotate;
        break;
    case 9:
        self->m_mode = &self->m_modeWall;
        break;
    default:
        self->m_mode = 0;
        ror_assert(D_002EB870, 0x7C3, D_002EBB70);
        break;
    }

    self->m_moveResult = 1;
    self->m_stuckTime = 0;
    if (self->m_mode != 0) {
        ((MagLifeBwnModeV *)self->m_mode)->vfunc01(self);
    }
    return 1;
}

extern "C" void bwnHold(MagLifeBwn *self)
{
    self->m_paused = 1;
    if (self->m_actor != 0) {
        self->m_pausedMotionNo = self->m_actor->getMotionNo();
        int motState = self->getMotionState();
        int flag = (motState >= 0) ? (self->m_tbl_motion_state[motState].m_flag & 0xF0) : 0x30;
        if (flag != 0) {
            if (flag == 0x10) {
                self->m_actor->changeMotion(self->m_actor->getMotionIDByName(D_002EB208), 0, 0.016666694f, -1, -1);
            } else if (flag == 0x30) {
                self->m_actor->m_motion_now.setMainSpeed(0.0f);
            }
        }
    }
    self->setSitMode(0);
}

extern "C" void bwnRelease(MagLifeBwn *self)
{
    self->m_paused = 0;
    DogActor *actor = self->m_actor;
    if (actor) {
        if (actor->m_motion_now.getMainMotionNo() != self->m_pausedMotionNo) {
            return bwnClearMode(self);
        }
        self->m_actor->m_motion_now.setMainSpeed(0.016666694f);
    }
}


extern "C" void renderPostProcess__10MagLifeBwn(MagLifeBwn *self)
{
    if (self->m_actor && self->m_paused == 0) {
        stepMotionState(self);
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBBF8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBC08);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwn", D_002EBC20);
