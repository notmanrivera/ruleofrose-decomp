// A film of the game shown again, from the options screen: the game's own film
// task (TskMovie), run by hand while the main loop keeps the rest standing
// still, as in the photo mode.
#include "enhance.h"
#include "game/gamflags.h"
#include "game/gamman.h"
#include "mag/magscene.h"
#include "mag/magsystem.h"
#include "unk/TskMsgMan.h"

void *operator new(unsigned int);
void operator delete(void *);
extern "C" int func_00192408(S2dMan *);
extern "C" void requestFadeOut(MagScene *arg0, int arg1, int arg2, int arg3);
extern "C" void func_001F438C(TskMovie *, const char *);
extern "C" int TskMovie__vfunc_04(TskMovie *arg0);
extern MagSystem D_006E9840;

static TskMovie *s_film;
static const char *s_name;
static int s_dark;              // frames until the picture is black

int ror_enhance_film()
{
    const int PLAYING = 1, FADE = 20, BLACK = 7;
    MagScene *scene = D_006E9840.getScene();
    if (s_name == 0) {
        s_name = ror_film_asked();
        if (s_name == 0) return 0;
        if (scene->m_sub_mode.m_mode != PLAYING || D_007812C0.m_pc == 0 || (D_007B2060->m_flags & 0x08000000)) {
            ror_notice("Not now");
            s_name = 0;
            return 0;
        }
        requestFadeOut(scene, FADE, BLACK, 0);
        s_dark = FADE + 2;
    } else if (s_film == 0) {
        if (--s_dark <= 0) {
            s_film = (TskMovie *)operator new(sizeof(TskMovie));
            func_001F438C(s_film, s_name);
        }
    } else if (TskMovie__vfunc_04(s_film) != 0) {
        s_film->TskMovie::term();
        operator delete(s_film);
        s_film = 0;
        s_name = 0;
        ror_film_running(0);
        return 0;
    }
    ror_film_running(1);
    return 1;
}

int ror_enhance_film_frame(MagScene *scene)
{
    if (s_name == 0) return 0;
    func_00192408((S2dMan *)scene->m_s2d_man);
    scene->m_life_man.live(1);
    return 1;
}
