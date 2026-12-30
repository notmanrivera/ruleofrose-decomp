// The port's optional changes to how the game plays. All are off (the game as
// it was) unless asked for with --improve or --settings; port/README.md lists
// them. The hooks in src/ are under `#ifdef ROR_ENHANCE`, which only the port
// defines, so the matching build never sees them.
#ifndef ROR_ENHANCE_H
#define ROR_ENHANCE_H

struct RorEnhance {
    float music, voices, effects;   // loudness of each, 1 = the game's
    float grain;        // of the film grain over the picture, 1 = the game's
    float finegrain;    // 1: that grain made anew, fine as film's
    float resolution;   // times the original picture each way, 1 = the game's
    float card;         // 1: the graphics card draws the original size too
    float glows;        // 1: a light's glow does not cut the one behind it
    float letters;      // 1: the texts at the size of the picture, not as squares
    float shade;        // behind the texts, 0-1
    float captions;     // 1: sounds that tell something, in words
    float smooth;       // a picture between every two
    float wide;         // the scene for a 16:9 screen
    float bright;       // of the picture, 1 = the game's
    float textures;     // 1: larger ones from the user's folder in place of the game's
    float models;       // 1: rooms with rounder things, from the user's folder
    float corners;      // the remaster's look: shade where things meet, 0-1
    float vignette;     // ... towards the edges of the picture, 0-1
    float colour;       // ... cool shadows, warm lights, 0-1
    float getup;        // speed of the rest of a fall, 1 = the game's
    float mercy;        // frames (30 a second) without damage once she is up again
    float swing;        // speed of a blow, 1 = the game's
    float reach;        // size of the weapon's hit spheres, 1 = the game's
    float cancel;       // 1: letting go of R1 before the blow lands stops it
    float aim;          // 1: the revolver shoots where she aims
    float boss;         // damage to bosses, 1 = the game's
    float menu;         // 1: the item menu starts on a usable action and wraps
    float map;          // 1: Select opens the map without carrying it
    float marks;        // 1: the map tells which doors are open, locked and not tried
    float goal;         // 1: and what to do now
    float find;         // 1: Brown's search leaves prints, says where it goes, and he comes when called
    float touch;        // how much farther she reaches for doors and things, 0 = the game's
    float hurt;         // damage she takes, 1 = the game's
    float strike;       // damage she deals, 1 = the game's
    float skip;         // 1: a button held runs the scenes fast
    float doors;        // 1: the way from one room to the next runs fast
    float sign;         // 1: a sign shows when something would answer the button
    float camera;       // 1: the right stick or the mouse turns the camera around her
    float brown;        // what a bite of Brown's takes, 0 = he only barks at most foes, as in the game
    float stay;         // 1: the foes she beat do not come back while the story stands still
    float space;        // 1: what does not fit in her hands goes to the storage
    float sort;         // 1: the item menu opens with the things in order
    float weapons;      // 1: a button takes the next weapon
    float quicksave;    // 1: a key saves anywhere, another goes back there
    float autosave;     // 1: each room and each step of the story is saved
    float retry;        // 1: after her death she goes on from the newest of those
    float hide;         // things to find lie in each other's places, another way with each number
    float dress, coat;  // hers and Brown's, 0 = the story's
    float fingers;      // 1: a touch screen works the menus and the map
    float rest;         // 1: the game waits while its window is minimised
    float dev;          // 1: the menu has tools to try the game
    float feats;        // 1: achievements are kept
    float photo;        // 1: a key stops the game and frees the camera
    float dodge;        // 1: a quick step no blow or grab reaches
};

#ifdef __cplusplus
extern "C" {
#endif
extern RorEnhance g_enhance;

// port/src/game/enhance.cpp
struct MnuSprElem;
class MagLifePC;
struct MnuMapEntry;
struct BedPad;
class GamTrgMan;
class MagScene;
struct EmyMain;
struct EmyManager;
void ror_enhance_pc_live(MagLifePC *pc);        // once per frame, after her mode ran
int ror_enhance_dodge(MagLifePC *pc, BedPad *pad);      // true: she is dodging, no other input counts
int ror_enhance_hurt(int damage);
int ror_enhance_touch(unsigned int flg);        // trigger loop: true: leave this one out of the second look
void ror_enhance_touch_again(GamTrgMan *self, float *pos, float *rot);  // ... and its end
void ror_enhance_leave(int id, int script);     // a trigger's script begins: a way out, perhaps
void ror_enhance_jump();                        // ... it is: the next room will load
void ror_enhance_arrive();                      // ... and it is ready
int ror_enhance_stay();                         // true: it was not a way out, this time
int ror_enhance_looking();                      // true: the trigger loop is only asked, nothing may happen
void ror_enhance_answers();                     // ... and a trigger says yes
void ror_enhance_look(GamTrgMan *self, float *pos, float *rot);     // its end: asks
void ror_enhance_camera(MagScene *scene);       // once per frame at play, after the game placed it
int ror_enhance_camera_back();                  // L2 or R2: true: it was hers, and is the game's again
int ror_enhance_brown_bites();                  // true: he goes for this foe, not only barks
int ror_enhance_brown_biting(int foe);          // each frame of a bite; true: he lets go
int ror_enhance_stay_down();                    // true: a fallen foe does not get up, nor is replaced
void ror_enhance_fell(EmyMain *foe);            // one is dead
void ror_enhance_foe(EmyMain *foe);             // a room makes one
void ror_enhance_fallen(EmyManager *self);      // each frame, before the foes think
void ror_enhance_forget();                      // a chapter or a saved game begins
int ror_enhance_room(unsigned short uid, int num);       // her hands are full: the slot now free, below 0: `uid` went to the storage
void ror_enhance_sort();                        // the item menu opens
void ror_enhance_choose(MnuSprElem *sprite);     // the action under the item menu's cursor changed
void ror_enhance_chosen(MnuSprElem *sprite, bool drawing);      // around the drawing of each menu sprite: that one goes in yellow chalk
void ror_enhance_saves();                       // each frame: the quick save and the saves by itself (saves.cpp)
void ror_enhance_saves_free(MagLifePC *pc);     // before those: she can be moved
int ror_enhance_title();                        // the title's menu, each frame: true: a save is loading
void ror_enhance_retry();                       // she died, and the title is next
int ror_enhance_mercy();                        // true: she cannot be hurt now
int ror_enhance_damage(int target, int damage); // what she deals to `target`

// port/src/game/keycaps.cpp
struct S2dMes;
int ror_keycap(const char *label, float x, float y, float w, float h);     // the picture of a key: 0 nothing, 1 edge, 2 face, 3 ink; "@X": the pad's cross
void ror_enhance_buttons(S2dMes *self);         // the menus' button pictures, as keys

// port/src/game/map.cpp
void ror_enhance_map(const struct MnuMapEntry *page, const float *view, float scale);    // each frame the map is drawn and at rest
void ror_enhance_goal();                        // the map, each frame

// port/src/host/language.cpp
const char *ror_text(const char *text);         // what to show instead; the same, without --text
#define ror_plain(c) (((c) >= ' ' && (c) != '@' && (c) != '`') || (unsigned char)(c) >= 0xA0)      // not one of the wide letters
int ror_letters(int slot, const char **letter); // the letter (UTF-8) to draw at 0xA0 + slot of the font; false: none

// port/src/game/letters.cpp
struct FntDataHdr;
void ror_enhance_font(FntDataHdr *font);        // one is loaded

// port/src/host/video.cpp
void ror_rumble(int small, int big);            // the pad's motors: on or off, 0-255; below 0: as it was

// port/src/host/gs.cpp
int ror_fine_grain(void);                       // the graphics card draws the grain, told how much by GS_GRAIN
enum { GS_GRAIN = 0x7F };                       // a register the GS does not have: strength, and the grain's number << 16

// port/src/game/wide.cpp
int ror_wide(void);                             // the picture made now is a 16:9 one
void ror_enhance_view(float *minX, float *maxX, float minY, float maxY);
int ror_wide_x(int x);                          // of the screen, in GS units: flat things keep their shape
int ror_wide_box(int x, int left, int right);   // the same for a box, unless it covers the screen

// port/src/game/film.cpp
int ror_enhance_film();                         // the main loop: true: a film is shown again, nothing else goes on
int ror_enhance_film_frame(MagScene *scene);    // true: this frame of the scene is its

// port/src/game/hide.cpp
void ror_enhance_begin_hide();                  // a chapter or a saved game begins
void ror_enhance_placed(unsigned int oid, unsigned short uid, int area, const float *pos);      // a thing to find lies there
void ror_enhance_hide();                        // a room is about to be built

// port/src/game/dress.cpp
class GamMan;
void ror_enhance_dress(GamMan *self);           // a room is about to be built

// port/src/game/photo.cpp
int ror_enhance_photo();                        // the main loop: true: the game stands still, only pictures are made
int ror_enhance_photo_frame(MagScene *scene);   // true: this frame of the scene is its

// port/src/game/captions.cpp
struct GamSndMan;
void ror_enhance_sound(GamSndMan *self, int id, int left, int right);   // one starts, or goes on; how loud, 0-128

// port/src/game/find.cpp
void ror_enhance_find(MagScene *scene);         // once per frame at play, after the camera
void ror_enhance_called();                      // she calls him

// port/src/host/options.cpp
struct RorDot { float x, y, w, h, light; };     // middle, half sizes, 0-1: in the game's 512x448 picture
void ror_prints(const struct RorDot *dots, int num);     // for this frame
enum { ROR_MARK_OPEN, ROR_MARK_LOCKED, ROR_MARK_KEY, ROR_MARK_NEW };
struct RorMapMark { float x, y; int kind; };    // in the game's 512x448 picture
int ror_ticks(void);                            // the game's frames so far, 30 a second
void ror_caption(const char *text, int side);   // for a moment; -1: at the left, 0: in the middle, 1: at the right
void ror_map_goal(const char *line);             // for this frame: high on the map
void ror_map_marks(const struct RorMapMark *marks, int num, int chosen, const char *line, const char *more);   // for this frame; `chosen`, or -1: the one the two lines are about

// port/src/game/dev.cpp
enum { ROR_DEV_ROOM, ROR_DEV_THING, ROR_DEV_FOES, ROR_DEV_HURT, ROR_DEV_HEALTH, ROR_DEV_STEP, ROR_DEV_CHAPTER, ROR_DEV_SMELL, ROR_DEV_DROP, ROR_DEV_KINDS };
void ror_enhance_dev(EmyManager *foes);         // each frame at play
int ror_dev_next(int kind, int now, int by);    // below 0: none
const char *ror_dev_name(int kind, int which);
int ror_dev_step();
// port/src/host/tour.cpp
void ror_tour(int chapter, int room, int changing);     // each frame at play
// port/src/host/options.cpp
int ror_dev_asked(int *kind, int *value);       // one thing to do, once
int ror_file_exists(const char *path);          // on the disc

// port/src/host/feats.cpp
enum { ROR_FEAT_FELL, ROR_FEAT_TRAIL, ROR_FEAT_THING, ROR_FEAT_DIED };
void ror_feat(int kind, int value);             // ... happened (THING: its uid)

// port/src/host/gallery.cpp
const char *ror_film_asked();                   // a file of movie/, once, or 0
void ror_film_running(int on);                  // each frame of it: only its sound is heard

// port/src/host/input.cpp
enum { ROR_SCREEN_MENU, ROR_SCREEN_MAP, ROR_SCREEN_LIST, ROR_SCREEN_PLAY, ROR_SCREEN_PHOTO, ROR_SCREENS };
void ror_keys_screen(int screen, int zoomed);   // each frame, by a screen with keys of its own
enum { ROR_ASK_NONE, ROR_ASK_SAVE, ROR_ASK_LOAD };
void ror_map_drag(float *x, float *y, float w, float h);       // adds how far the map was dragged, of a view of that size
int ror_save_key();                             // which was asked for since the last call
enum { ROR_SAVE_QUICK, ROR_SAVE_AUTO };
int ror_save_file(int which, void *buf, int size, int write);   // beside the memory card's files; false: it did not work
int ror_save_newest();
void ror_notice(const char *text);              // a line of text on the picture, for a moment
int ror_photo_key();                            // true once for each press of the photo key
struct RorPhoto { float yaw, pitch, ahead, side, up, zoom; int leave; };        // radians, then -1 to 1
void ror_photo_controls(struct RorPhoto *out);  // each frame of the photo mode; keeps the picture when asked for
int ror_weapon_key();                           // the same, of the key that changes weapons
int ror_dodge_key();                            // true once for each press of the dodge key
void ror_hurry_door(int vsyncs);                // run fast for so long, at most
void ror_scene_running();                       // each frame of a scene or a film
void ror_show_sign();                           // something would answer the button
int ror_look(float *yaw, float *pitch);         // how far to turn the camera since the last call, radians; false: she is not at play
int ror_prompt_keys();                          // 1 + the screen: show its keys, 0: the pad's buttons
const char *ror_key_label(unsigned int button); // of a pad button; "@R": the mouse's right button
#ifdef __cplusplus
}
#endif

#endif
