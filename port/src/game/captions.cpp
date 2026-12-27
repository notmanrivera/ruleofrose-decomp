// What is heard, in words on the picture, at the side it comes from
// (--improve captions, enhance.h). The disc's table of sounds gives each one a
// name; only those that tell her something have words here.
#include "enhance.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "sdk/string.h"

extern "C" int func_001E4908(GamSndMan *arg0, int arg1, SND_PARAM **arg2, int arg3);

enum {
    QUIET = 12,         // of 128: not heard over the rest
    AGAIN = 8 * 30      // frames without a sound before its words show again
};

struct Caption { const char *name, *text; };        // `name`: how the sound's begins
static const Caption kCaptions[] = {
    {"dog_growl", "Brown growls"}, {"dog_bark", "Brown barks"}, {"dog_roar", "Brown barks loudly"},
    {"dog_howl", "Brown howls"}, {"dog_yelp", "Brown yelps in pain"}, {"dog_bite", "Brown bites"},
    {"pc_breath_near_dead", "Jennifer gasps, badly hurt"}, {"pc_breath_empty", "Jennifer is out of breath"},
    {"emy_i_", "Imps murmur"}, {"emy2_i_", "Imps murmur"}, {"EMY3_i_", "Imps murmur"},
    {"emy_p_voice", "Something grunts"}, {"emy_g_voice", "Something bleats"},
    {"emy_b_voice", "Something shrieks"}, {"emy_f_voice", "Something gurgles"},
    {"emy_zs_foot", "Small steps"}, {"emy2_zs_foot", "Small steps"}, {"EMY3_zs_foot", "Small steps"},
    {"emy_zl_foot", "Heavy steps"}, {"emy2_zl_foot", "Heavy steps"}, {"EMY3_zl_foot", "Heavy steps"},
    {"emy_zb_foot", "Heavy steps"}, {"emy2_zb_foot", "Heavy steps"}, {"EMY3_zb_foot", "Heavy steps"},
    {"hoff_vo", "A man's voice"}, {"hoff_fs", "A man's steps"}, {"hoff_swing", "A cane cuts the air"},
    {"cl_vo", "A strangled voice"}, {"cl_water", "Water drips"}, {"cl_rope", "A rope creaks"}, {"cl_kassha", "A pulley turns"},
    {"sd_vo", "A man howls like a dog"}, {"sd_fs", "Quick steps"}, {"sd_wall", "Something hits the wall"},
    {"wa_rat", "A rat squeaks"}, {"wg_rat", "A rat squeaks"}, {"wa_goat", "A goat bleats"}, {"wa_chickens", "Hens cluck"},
    {"wa_pig", "A pig grunts"}, {"wa_rabbit", "Something small runs"}, {"wa_mishin", "A sewing machine"}, {"wo_mishin", "A sewing machine"},
    {"wo_sewing_machine", "A sewing machine"}, {"wo_ticktack", "A clock ticks"}, {"wo_skip_needle", "A record skips"},
    {"wo_attention", "A loudspeaker calls"}, {"wo_broke_dish", "A dish breaks"}, {"wo_dog_cry", "A dog cries, far away"},
    {"wo_lock_the_door", "A door is locked"}, {"wo_seimon", "The gate closes"}, {"wo_pump", "A pump works"},
    {"wa_footstep_run", "Someone runs"}, {"wo_footstep_run", "Someone runs"}, {"elevator_beep", "The lift rings"},
    {"wa_creak", "Wood creaks"}, {"wo_creak", "Wood creaks"}, {"wa_gass", "Gas hisses"},
    {"env_os_thunder", "Thunder"}, {"env_on_owl", "An owl hoots"}, {"env_gr_scratch", "Something scratches"},
    {"env_ap_break", "Something breaks, below"},
    {"ev1_puppy_cry", "A puppy cries"}, {"ev1_dog", "A dog barks"}, {"ev1_chime", "A chime"}, {"ev2_chaim", "A chime"},
    {"ev1_xavier_laught", "A boy laughs"}, {"ev1_susan_laught", "A girl laughs"}, {"ev1_meg_laught", "A girl laughs"},
    {"ev1_kids", "Children, close by"}, {"ev1_footstep", "Someone runs"}, {"ev1_shovel", "Someone digs"}, {"ev1_gate", "The gate closes"},
    {"ev2_cry", "A girl cries"}, {"ev2_olivia_cry", "A girl cries"}, {"ev3_olivia_cry", "A girl cries"}, {"ev2_laugh", "A girl laughs"},
    {"ev2_ama_laught", "A girl laughs"}, {"ev2_spkeaker", "A loudspeaker crackles"}, {"ev2_escape", "Someone runs away"},
    {"ev2_hit_wall", "Something hits the wall"}, {"ev2_kick_wall", "Someone kicks the wall"}, {"ev2_brown", "A dog whines"},
    {"ev2_josh", "Someone runs"}, {"ev3_rabbit", "Something small runs"}, {"ev3_jn_knock", "A knock at the door"},
    {"ev3_imp_knock", "A knock at the door"}, {"ev3_knock", "A knock at the door"}, {"ev3_run", "Someone runs"}, {"ev3_gene", "A generator hums"},
    {"ev4_run", "Someone runs"}, {"ev4_gene", "A generator hums"}, {"ev4_fs_greg", "A man's steps"}, {"ev3_fs_greg", "A man's steps"},
    {"ev5_run", "Someone runs"}, {"ev5_knock", "A knock on glass"}, {"ev5_imps", "Imps murmur"}, {"ev5_laugh", "Someone laughs"},
    {"ev5_crush_glass", "Glass breaks"}, {"ev5_rope_creak", "A rope creaks"}, {"ev6_gunshot", "A shot"}, {"ev6_kids_cry", "Children cry"},
    {"ev6_break_wood", "A door breaks"}, {"ev6_escape", "Children run away"}, {"ev7_escape", "Children run away"},
    {"ev7_cry_dog", "A dog cries"}, {"ev7_close_gate", "The gate closes"}, {"ev7_bird", "Birds sing"},
    {"ev8_run", "Someone runs"}, {"ev8_knock", "A knock at the door"}, {"ev8_greg", "A man's steps"}, {"ev8_key_close", "A door is locked"},
    {"ev10_run", "Someone runs"}, {"ev10_sparrow", "A bird chirps"}, {"ev10_torimane", "Someone sings like a bird"}, {"ev10_kids", "Children run"},
    {"ev11_run", "Someone runs"}, {"ev11_goat", "A goat bleats"}, {"ev11_knock", "Knocks on the wall"}, {"ev11_meg_walk", "Someone walks"},
    {"ev11_gene", "A generator hums"}, {"ev11_dog", "A dog, in the snow"},
    {"ev12_run", "Someone runs"}, {"ev12_knock", "Knocks on the wall"}, {"ev12_water", "Water drips"}, {"ev12_gene", "A generator hums"},
};
enum { CAPTIONS = sizeof kCaptions / sizeof kCaptions[0] };
static int s_heard[CAPTIONS];       // when, last

void ror_enhance_sound(GamSndMan *self, int id, int left, int right)
{
    if (g_enhance.captions == 0.0f || (left < QUIET && right < QUIET)) return;
    SND_PARAM *sound;
    if (!func_001E4908(self, id, &sound, 1)) return;
    for (int i = 0; i < CAPTIONS; i++) {
        const Caption &c = kCaptions[i];
        if (strncmp(sound->name, c.name, strlen(c.name)) != 0) continue;
        const int now = ror_ticks();
        int last = 0;               // of any sound with the same words
        for (int k = 0; k < CAPTIONS; k++)
            if (strcmp(kCaptions[k].text, c.text) == 0 && s_heard[k] > last) last = s_heard[k];
        s_heard[i] = now;
        if (last == 0 || now - last > AGAIN) ror_caption(c.text, left > right * 3 / 2 ? -1 : right > left * 3 / 2 ? 1 : 0);
        return;
    }
}
