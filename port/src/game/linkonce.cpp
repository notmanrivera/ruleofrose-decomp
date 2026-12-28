// The small functions that g++ 2.96 emitted by itself or from class headers
// (`.gnu.linkonce`, 0x00282AEC-0x0029122C) and that src/ does not define,
// because its classes set their vtables by hand: accessors that return a
// constant, empty overrides, destructors that only run the base's. The PS2
// build takes them from the ELF; here they are called through the vtables
// that guest_vtables_install fills. Names are the ELF's (GCC 2 mangling).
#include "emy/emy.h"
#include "game/gamtrg.h"
#include "mag/maglifemenupbook.h"
#include "mag/maglifewindow.h"
#include "mag/magscene.h"
#include "unk/Eff0.h"
#include "unk/mnuBase.h"
#include "unk/WrdSrv.h"

#include <string.h>

#define RETURNS(name, value) extern "C" int name(void *) { return value; }
#define EMPTY(name) extern "C" void name(void *) {}

RETURNS(getName__9MagLifePC, 0)
RETURNS(pad__13MagLifePCModeR9MagLifePCRC6BedPad, 0)
RETURNS(getName__10MagLifeBwn, 0)
RETURNS(term__14MagLifeBwnModeR10MagLifeBwni, 1)
RETURNS(live__18MagLifeBwnModeNullR10MagLifeBwn, 0)
RETURNS(getName__14MagLifeBwnCtrl, 0)
RETURNS(getName__16MagLifeMenuPBook, 0)
RETURNS(getName__18MagLifeMenuBoard3D, 0)
RETURNS(getName__18MagLifeMenuSpecial, 0)
RETURNS(getName__19MagLifeMenuSpecial2, 0)
RETURNS(getName__18MagLifeFadeKeyHole, 0)
RETURNS(getName__10MagLifePos, 0)
RETURNS(processPad__13MagLifeWindowRC6BedPadT1, 0)
RETURNS(getName__13MagLifeWindow, 0)
RETURNS(getName__12MagLifeNoise, 0)
RETURNS(getName__11MagLifeTest, 0)
RETURNS(getName__18MagLifeWindowDebug, 0)
RETURNS(GetType__7HfmMain, 6)
RETURNS(GetType__7BdsMain, 5)
RETURNS(GetType__7BdlMain, 5)
RETURNS(GetType__7MrtMain, 7)
RETURNS(GetType__7ClrMain, 8)
RETURNS(GetType__7NorMain, 10)
RETURNS(GetType__7GrgMain, 9)
RETURNS(GetType__7FshMain, 3)
RETURNS(Exec__15FshOutDisappear, -1)
RETURNS(GetType__7GotMain, 2)
RETURNS(GetType__7PigMain, 1)
RETURNS(GetType__7DwfMain, 0)
RETURNS(Exec__15DwfOutDisappear, -1)
RETURNS(get_task_type__10EmyManager, 3)
RETURNS(renderMain__6EffBg1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(createPacketEntry__13EffBloodStay3P20tag_I3dRenderStage_s, 0)
RETURNS(renderMain__13EffBloodStay3PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(createPacketEntry__15EffBreath1SpaceP20tag_I3dRenderStage_s, 0)
RETURNS(renderMain__15EffBreath1SpacePQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(renderMain__10EffBreath2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(createPacketEntry__14EffCameraAnim1P20tag_I3dRenderStage_s, 0)
RETURNS(renderMain__14EffCameraAnim1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(createPacketEntry__8EffDust2P20tag_I3dRenderStage_s, 0)
RETURNS(renderMain__8EffDust2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(createPacketEntry__7EffFog2P20tag_I3dRenderStage_s, 0)
RETURNS(renderMain__7EffFog2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(createPacketEntry__7EffFog3P20tag_I3dRenderStage_s, 0)
RETURNS(renderMain__7EffFog3PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(liveMain__11EffFog3Dark, 0)
RETURNS(renderMain__11EffFog3DarkPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(renderMain__13EffFog3WeakUpPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(renderMain__8EffFoot1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(createPacketEntry__8EffFoot2P20tag_I3dRenderStage_s, 0)
RETURNS(renderMain__8EffFoot2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(renderMain__11EffGeneric1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(createPacketEntry__9EffLight3P20tag_I3dRenderStage_s, 0)
RETURNS(renderMain__9EffLight3PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(renderMain__10EffReload1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(createPacketEntry__9EffSteam1P20tag_I3dRenderStage_s, 0)
RETURNS(renderMain__9EffSteam1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(createPacketEntry__9EffSteam2P20tag_I3dRenderStage_s, 0)
RETURNS(renderMain__9EffSteam2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(renderMain__9EffWater1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t, 0)
RETURNS(get_task_type__16TskMoveTypeRound, 9)
RETURNS(get_task_type__12TskMoveSecta, 12)
RETURNS(get_task_type__9ScenePlay, 15)
RETURNS(get_task_type__11PLScenePlay, 15)
RETURNS(exec__11PLScenePlayiiPv, 0)
RETURNS(get_task_type__13EventTestTask, 2)

EMPTY(init__13MagLifePCModeR9MagLifePC)
EMPTY(live__17MagLifePCModeHoldR9MagLifePC)
EMPTY(setParam__14MagLifeBwnModeR10MagLifeBwniPv)
EMPTY(setParam__18MagLifeBwnModeMoveR10MagLifeBwniPv)
EMPTY(move__10MagLifePos)
EMPTY(Term__10HfmOutTest)
EMPTY(Term__13NorOutBrownEv)
EMPTY(Term__10NorOutCoax)
EMPTY(Term__10NorOutTest)
EMPTY(Term__11GrgOutEvent)
EMPTY(Term__10GrgOutTest)
EMPTY(Term__12FshOutAppear)
EMPTY(Term__10FshOutWait)
EMPTY(Term__15FshOutCollision)
EMPTY(Term__10FshOutTest)
EMPTY(Term__10GotOutTest)
EMPTY(Term__10PigOutTest)
EMPTY(Term__12DwfOutAppear)
EMPTY(Term__10DwfOutWait)
EMPTY(Term__10DwfOutTest)
EMPTY(init__10EmyManager)
EMPTY(term__10EmyManager)
EMPTY(updateZDepth__4Eff0)
EMPTY(render__13EffBloodStay3PQ24Eff011RENDERPARAM)
EMPTY(render__15EffBreath1SpacePQ24Eff011RENDERPARAM)
EMPTY(render__10EffBreath2PQ24Eff011RENDERPARAM)
EMPTY(render__14EffCameraAnim1PQ24Eff011RENDERPARAM)
EMPTY(render__8EffDust2PQ24Eff011RENDERPARAM)
EMPTY(render__7EffFog2PQ24Eff011RENDERPARAM)
EMPTY(render__7EffFog3PQ24Eff011RENDERPARAM)
EMPTY(render__11EffFog3DarkPQ24Eff011RENDERPARAM)
EMPTY(render__13EffFog3WeakUpPQ24Eff011RENDERPARAM)
EMPTY(render__8EffFoot1PQ24Eff011RENDERPARAM)
EMPTY(render__8EffFoot2PQ24Eff011RENDERPARAM)
EMPTY(renderPreMain__9EffLight3PQ24Eff011RENDERPARAM)
EMPTY(render__9EffSteam1PQ24Eff011RENDERPARAM)
EMPTY(render__9EffSteam2PQ24Eff011RENDERPARAM)
EMPTY(init__16TskMoveTypeRound)
EMPTY(init__12TskMoveSecta)
EMPTY(init__8TskMovie)
EMPTY(init__11PLScenePlay)
EMPTY(term__11PLScenePlay)
EMPTY(term__13EventTestTask)

// Destructors. GCC 2's take flags (bit 0: delete the object).
extern "C" void _$_6EmyOut(void *, int);
extern "C" void _$_4Eff0(void *, int);
#define DESTROYS(name, base) extern "C" void name(void *self, int flags) { base(self, flags); }

DESTROYS(_$_10HfmOutWalk, _$_6EmyOut)
DESTROYS(_$_10HfmOutSlap, _$_6EmyOut)
DESTROYS(_$_11HfmOutBreak, _$_6EmyOut)
DESTROYS(_$_10HfmOutRide, _$_6EmyOut)
DESTROYS(_$_10HfmOutDead, _$_6EmyOut)
DESTROYS(_$_9HfmOutWin, _$_6EmyOut)
DESTROYS(_$_12HfmOutBitten, _$_6EmyOut)
DESTROYS(_$_13HfmOutCounter, _$_6EmyOut)
DESTROYS(_$_10HfmOutTest, _$_6EmyOut)
DESTROYS(_$_10BdsOutWalk, _$_6EmyOut)
DESTROYS(_$_12BdsOutStared, _$_6EmyOut)
DESTROYS(_$_12BdsOutSearch, _$_6EmyOut)
DESTROYS(_$_9BdsOutAtk, _$_6EmyOut)
DESTROYS(_$_9BdsOutWin, _$_6EmyOut)
DESTROYS(_$_10BdsOutDead, _$_6EmyOut)
DESTROYS(_$_10BdlOutWalk, _$_6EmyOut)
DESTROYS(_$_12BdlOutStared, _$_6EmyOut)
DESTROYS(_$_12BdlOutSearch, _$_6EmyOut)
DESTROYS(_$_9BdlOutAtk, _$_6EmyOut)
DESTROYS(_$_9BdlOutWin, _$_6EmyOut)
DESTROYS(_$_10BdlOutDead, _$_6EmyOut)
DESTROYS(_$_11MrtOutSerch, _$_6EmyOut)
DESTROYS(_$_9MrtOutAtk, _$_6EmyOut)
DESTROYS(_$_9MrtOutWin, _$_6EmyOut)
DESTROYS(_$_8ClrOutUp, _$_6EmyOut)
DESTROYS(_$_13ClrOutDeathUp, _$_6EmyOut)
DESTROYS(_$_10ClrOutMove, _$_6EmyOut)
DESTROYS(_$_9ClrOutAtk, _$_6EmyOut)
DESTROYS(_$_12NorOutAttack, _$_6EmyOut)
DESTROYS(_$_12NorOutBitten, _$_6EmyOut)
DESTROYS(_$_10NorOutWalk, _$_6EmyOut)
DESTROYS(_$_10NorOutDead, _$_6EmyOut)
DESTROYS(_$_13NorOutBrownEv, _$_6EmyOut)
DESTROYS(_$_13NorOutCounter, _$_6EmyOut)
DESTROYS(_$_10NorOutCoax, _$_6EmyOut)
DESTROYS(_$_10NorOutTest, _$_6EmyOut)
DESTROYS(_$_11GrgOutCatch, _$_6EmyOut)
DESTROYS(_$_12GrgOutBitten, _$_6EmyOut)
DESTROYS(_$_15GrgOutDisappear, _$_6EmyOut)
DESTROYS(_$_11GrgOutEvent, _$_6EmyOut)
DESTROYS(_$_10GrgOutWalk, _$_6EmyOut)
DESTROYS(_$_10GrgOutTest, _$_6EmyOut)
DESTROYS(_$_15FshOutDisappear, _$_6EmyOut)
DESTROYS(_$_12FshOutAppear, _$_6EmyOut)
DESTROYS(_$_9FshOutAtk, _$_6EmyOut)
DESTROYS(_$_10FshOutWait, _$_6EmyOut)
DESTROYS(_$_10FshOutWalk, _$_6EmyOut)
DESTROYS(_$_11FshOutSerch, _$_6EmyOut)
DESTROYS(_$_11FshOutRound, _$_6EmyOut)
DESTROYS(_$_12FshOutStared, _$_6EmyOut)
DESTROYS(_$_15FshOutCollision, _$_6EmyOut)
DESTROYS(_$_9FshOutWin, _$_6EmyOut)
DESTROYS(_$_10FshOutTest, _$_6EmyOut)
DESTROYS(_$_10FshOutDead, _$_6EmyOut)
DESTROYS(_$_11GotOutParts, _$_6EmyOut)
DESTROYS(_$_10GotOutTest, _$_6EmyOut)
DESTROYS(_$_11PigOutParts, _$_6EmyOut)
DESTROYS(_$_12PigOutTackle, _$_6EmyOut)
DESTROYS(_$_10PigOutTest, _$_6EmyOut)
DESTROYS(_$_15DwfOutDisappear, _$_6EmyOut)
DESTROYS(_$_12DwfOutAppear, _$_6EmyOut)
DESTROYS(_$_10DwfOutWait, _$_6EmyOut)
DESTROYS(_$_10DwfOutWalk, _$_6EmyOut)
DESTROYS(_$_11DwfOutSerch, _$_6EmyOut)
DESTROYS(_$_12DwfOutPickup, _$_6EmyOut)
DESTROYS(_$_13DwfOutAtkNear, _$_6EmyOut)
DESTROYS(_$_12DwfOutAtkFar, _$_6EmyOut)
DESTROYS(_$_12DwfOutStared, _$_6EmyOut)
DESTROYS(_$_9DwfOutWin, _$_6EmyOut)
DESTROYS(_$_11DwfOutParts, _$_6EmyOut)
DESTROYS(_$_10DwfOutTest, _$_6EmyOut)
DESTROYS(_$_10DwfOutFort, _$_6EmyOut)
DESTROYS(_$_14DwfOutIrritate, _$_6EmyOut)
DESTROYS(_$_10DwfOutDead, _$_6EmyOut)

DESTROYS(_$_14EffBloodSpray1, _$_4Eff0)
DESTROYS(_$_14EffBloodSpray2, _$_4Eff0)
DESTROYS(_$_13EffBloodStay1, _$_4Eff0)
DESTROYS(_$_13EffBloodStay2, _$_4Eff0)
DESTROYS(_$_17EffBloodStay3Prim, _$_4Eff0)
DESTROYS(_$_15EffBreath1Space, _$_4Eff0)
DESTROYS(_$_10EffBreath1, _$_4Eff0)
DESTROYS(_$_10EffBreath2, _$_4Eff0)
DESTROYS(_$_14EffBreath2Prim, _$_4Eff0)
DESTROYS(_$_16EffBreath2Ground, _$_4Eff0)
DESTROYS(_$_14EffCameraAnim1, _$_4Eff0)
DESTROYS(_$_8EffDust2, _$_4Eff0)
DESTROYS(_$_12EffDust2Prim, _$_4Eff0)
DESTROYS(_$_8EffFire1, _$_4Eff0)
DESTROYS(_$_10EffFire1Ex, _$_4Eff0)
DESTROYS(_$_8EffFire2, _$_4Eff0)
DESTROYS(_$_7EffFog1, _$_4Eff0)
DESTROYS(_$_7EffFog2, _$_4Eff0)
DESTROYS(_$_11EffFog2Prim, _$_4Eff0)
DESTROYS(_$_11EffFog3Dark, _$_4Eff0)
DESTROYS(_$_13EffFog3WeakUp, _$_4Eff0)
DESTROYS(_$_8EffFoot1, _$_4Eff0)
DESTROYS(_$_12EffFoot1Prim, _$_4Eff0)
DESTROYS(_$_8EffFoot2, _$_4Eff0)
DESTROYS(_$_12EffFoot2Prim, _$_4Eff0)
DESTROYS(_$_9EffLight1, _$_4Eff0)
DESTROYS(_$_9EffLight2, _$_4Eff0)
DESTROYS(_$_12EffFindItem1, _$_4Eff0)
DESTROYS(_$_15EffMuzzleFlash1, _$_4Eff0)
DESTROYS(_$_9EffSteam1, _$_4Eff0)
DESTROYS(_$_13EffSteam1Prim, _$_4Eff0)
DESTROYS(_$_9EffSteam2, _$_4Eff0)
DESTROYS(_$_13EffSteam2Prim, _$_4Eff0)
DESTROYS(_$_9EffCloud1, _$_4Eff0)

// MagLife0's destructor does nothing.
#define DELETES(name) extern "C" void name(void *self, int flags) { if (flags & 1) operator delete(self); }

DELETES(_$_14MagLifeBwnCtrl)
DELETES(_$_10MagLifePos)
DELETES(_$_13MagLifeWindow)
DELETES(_$_11MagLifeTest)
DELETES(_$_18MagLifeWindowDebug)

extern "C" void _$_7ObjStat(void *, int);
DESTROYS(_$_8FCHRstat, _$_7ObjStat)
extern "C" void _$_8ACHRstat(ACHRstat *self, int flags)
{
    achrEndTasks(self);
    _$_7ObjStat(self, flags);
}

extern "C" void _$_8MnuDiary(void *, int);
extern "C" void _$_8MnuPBook(void *, int);
extern "C" void _$_16MagLifeMenuPBook(MagLifeMenuPBook *self, int flags)
{
    _$_8MnuDiary(self->m_diary, 2);
    _$_8MnuPBook(self->m_pbook, 2);
    if (flags & 1)
        operator delete(self);
}

// The rest have a body.
extern "C" void live__10MagLifePos(MagLifePos *self) { self->m_frame++; }
static void move_by(DogVector &v, const DogVector &d)
{
    v.m_x += d.m_x;
    v.m_y += d.m_y;
    v.m_z += d.m_z;
    v.m_w = 1.0f;
}
extern "C" void updatePos__10MagLifePos(MagLifePos *self)
{
    move_by(self->m_pos, self->m_unk40);
}
extern "C" void updateSpeed__10MagLifePos(MagLifePos *self)
{
    move_by(self->m_unk40, self->m_unk50);
}

extern "C" void liveActivateExec__4Eff0(Eff0 *self) { self->m_flags &= 0xFFF7; }

extern "C" int isInit__7mnuBase(MnuBase *self) { return self->m_flags & 1; }
extern "C" int getType__C7mnuBase(MnuBase *self) { return self->m_type; }
extern "C" int getFlags__C7mnuBase(MnuBase *self) { return self->m_flags; }

extern "C" void term__16MagLifeMenuPBook(MagLifeMenuPBook *self)
{
    if (self->m_menu)
        self->m_menu->vfunc03();
}
extern "C" int isInit__16MagLifeMenuPBook(MagLifeMenuPBook *self)
{
    return self->m_menu ? self->m_menu->vfunc04() : 0;
}

// The getters that a character's tables of member functions point to
// (achrSetValue): each writes a value into *out.
#define GETS(name, cls, type, expr) \
    extern "C" void name(cls *self, void *out) { *(type *)out = self->expr; }
// The same through the entry of the character's kind, when there is one.
#define GETS_FROM(name, info, type, expr) \
    extern "C" void name(ACHRstat *self, void *out) { if (self->info) *(type *)out = self->info->expr; }

GETS(get_o_oid__7ObjStatPv, ObjStat, int, m_oid)
GETS(get_o_uid__7ObjStatPv, ObjStat, unsigned short, m_uid)
GETS(get_o_chr_id__7ObjStatPv, ObjStat, int, m_chrID)
GETS(get_o_stat__7ObjStatPv, ObjStat, int, m_curStat)
GETS(get_o_area_no__7ObjStatPv, ObjStat, int, m_areaNo)
GETS(get_o_inu_func__7ObjStatPv, ObjStat, int, m_inuFunc)
GETS(get_o_scale__7ObjStatPv, ObjStat, float, m_scale)
extern "C" void get_o_secta_id__7ObjStatPv(ObjStat *self, void *out)
{
    *(int *)out = self->m_secta ? self->m_secta->m_id : -1;
}
extern "C" void get_o_pos__7ObjStatPv(ObjStat *self, void *out) { objGetPos(self, (float *)out); }
extern "C" void get_o_rot__7ObjStatPv(ObjStat *self, void *out) { objGetRot(self, (float *)out); }

GETS(get_a_move_type__8ACHRstatPv, ACHRstat, int, m_moveTaskID)
GETS(get_a_offset_rot__8ACHRstatPv, ACHRstat, float, m_offsetRot)
GETS(get_a_lp__8ACHRstatPv, ACHRstat, unsigned short, m_lp)
GETS_FROM(get_o_name_eng__8ACHRstatPv, m_unqInfo, const char *, m_nameEng)
GETS_FROM(get_o_name_jpn__8ACHRstatPv, m_unqInfo, const char *, m_nameJpn)
GETS_FROM(get_o_icon_no__8ACHRstatPv, m_unqInfo, unsigned short, m_iconNo)
GETS_FROM(get_o_chr_id_high__8ACHRstatPv, m_unqInfo, unsigned short, m_chrIdHigh)
GETS_FROM(get_o_chr_id_low__8ACHRstatPv, m_unqInfo, unsigned short, m_chrIdLow)
GETS_FROM(get_o_smell_uid_1__8ACHRstatPv, m_unqInfo, unsigned short, m_smellUid1)
GETS_FROM(get_o_smell_uid_2__8ACHRstatPv, m_unqInfo, unsigned short, m_smellUid2)
GETS_FROM(get_o_smell_uid_3__8ACHRstatPv, m_unqInfo, unsigned short, m_smellUid3)
GETS_FROM(get_a_max_lp__8ACHRstatPv, m_unqStat, unsigned short, m_maxLp)
GETS_FROM(get_a_st__8ACHRstatPv, m_unqStat, unsigned short, m_st)
GETS_FROM(get_a_def__8ACHRstatPv, m_unqStat, unsigned short, m_def)
GETS_FROM(get_a_avoid__8ACHRstatPv, m_unqStat, unsigned short, m_avoid)
GETS_FROM(get_a_agi__8ACHRstatPv, m_unqStat, unsigned short, m_agi)
GETS_FROM(get_a_neck_rot_range__8ACHRstatPv, m_unqStat, unsigned short, m_neckRotRange)
extern "C" void get_o_menu_offset_pos__8ACHRstatPv(ACHRstat *self, void *out)
{
    if (self->m_unqInfo)
        memcpy(out, self->m_unqInfo->m_menuOffsetPos, sizeof(self->m_unqInfo->m_menuOffsetPos));
}
extern "C" void get_o_menu_offset_rot__8ACHRstatPv(ACHRstat *self, void *out)
{
    if (self->m_unqInfo)
        memcpy(out, self->m_unqInfo->m_menuOffsetRot, sizeof(self->m_unqInfo->m_menuOffsetRot));
}
extern "C" void get_o_node_name__8ACHRstatPv(ACHRstat *self, void *out)
{
    if (self->m_unqInfo)
        strcpy((char *)out, self->m_unqInfo->m_nodeName);
}

EMPTY(default_func__7EmyMain)
extern "C" void func_count__7EmyMain(EmyMain *self) { self->m_funcCount++; }

// The menus' life objects hand term() and isInit() to the menu they hold.
#define MENU(life, menu, termFunc, isInitFunc) \
    extern "C" void termFunc(menu *theMenu); \
    extern "C" int isInitFunc(menu *theMenu); \
    void life::term() { termFunc(getMenu()); } \
    int life::isInit() { return isInitFunc(getMenu()); }
MENU(MagLifeMenuMcd, MnuMcd, mnuMcdTerm, mnuMcdIsActive)
MENU(MagLifeMenuNow, MnuNow, mnuNowTerm, mnuNowIsActive)
MENU(MagLifeMenuOpt, MnuOpt, mnuOptTerm, mnuOptIsActive)
MENU(MagLifeMenuItem, MnuItem, mnuItemTerm, mnuItemIsActive)
MENU(MagLifeMenuLoad, MnuSvld, mnuSvldTerm, mnuSvldIsActive)
MENU(MagLifeMenuSave, MnuSvld, mnuSvldTerm, mnuSvldIsActive)
MENU(MagLifeMenuMovie, MnuMovie, mnuMovieTerm, mnuMovieIsActive)
MENU(MagLifeMenuStock, MnuStock, mnuStockTerm, mnuStockIsActive)
MENU(MagLifeMenuTitle, MnuTitle, mnuTitleTerm, mnuTitleIsActive)
MENU(MagLifeMenuSelLang, MnuSelectLanguage, selectLanguageTerm, selectLanguageIsActive)
extern "C" int func_00194960(MnuMap *theMenu);
void MagLifeMenuMap::term() { func_00194960(getMenu()); }
int MagLifeMenuMap::isInit() { return getMenu()->m_flags & 1; }

extern "C" void __cxa_pure_virtual();
extern "C" void __pure_virtual() { __cxa_pure_virtual(); }
