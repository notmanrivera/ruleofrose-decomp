// The photo mode (--improve photo, enhance.h): the game stands still and the
// camera goes where the player takes it, not far from where it was. The main
// loop only makes pictures meanwhile, so every task and script goes on after
// it where it was.
#include "enhance.h"
#include "game/gamman.h"
#include "mag/magscene.h"
#include "mag/magsystem.h"
#include "sdk/math.h"

extern "C" float sceneCollideSegment(MagScene *self, DogModelHit *theHit, DogVector *theFrom, DogVector *theTo, int theNo);
extern "C" void sceneTurnBillboards(MagScene *self);
extern MagSystem g_magSystem;

static const float PACE = 9.0f;             // units a frame; she is some 160 tall
static const float FARTHEST = 900.0f;       // from where the camera was
static const float WALL = 30.0f;            // the walls keep it so far
static const float STEEPEST = 1.45f;        // radians up or down
static const float FOV_LEAST = 0.2f, FOV_MOST = 1.75f;

struct Kept { DogEntityVec pos, rot; float fov; };
static bool s_on;
static Kept s_was;
static DogVector s_at;
static float s_yaw, s_pitch, s_fov;

static void leave(MagScene *scene)
{
    DogCamera *camera = scene->getCamera();
    camera->m_pos = s_was.pos;
    camera->m_rot = s_was.rot;
    camera->m_fov = s_was.fov;
    camera->m_dirty = 1;
    camera->transform();
    sceneTurnBillboards(scene);
    s_on = false;
}

int ror_enhance_photo()
{
    const int PLAYING = 1;
    MagScene *scene = g_magSystem.getScene();
    const int asked = ror_photo_key();
    if (s_on || !asked || g_enhance.photo == 0.0f) return s_on;
    DogCamera *camera = scene->getCamera();
    if (scene->m_sub_mode.m_mode != PLAYING || g_gamMan.m_pc == 0 || camera->m_parent != 0) {
        ror_notice("Not now");
        return 0;
    }
    s_was.pos = camera->m_pos;
    s_was.rot = camera->m_rot;
    s_was.fov = s_fov = camera->m_fov;
    s_at = DogVector(camera->m_pos.m_x, camera->m_pos.m_y, camera->m_pos.m_z, 1.0f);
    s_yaw = camera->m_rot.m_y;
    s_pitch = camera->m_rot.m_x;
    s_on = true;
    return 1;
}

// In place of the scene's frame; true: the photo mode is on.
int ror_enhance_photo_frame(MagScene *scene)
{
    if (!s_on) return 0;
    RorPhoto want;
    ror_photo_controls(&want);
    if (want.leave) {
        leave(scene);
        return 1;
    }
    // of the axes a camera has here, Y goes down and Z ahead
    const float slow = s_fov / 1.0471976f;      // near things pass faster
    s_yaw += want.yaw * slow;
    s_pitch += want.pitch * slow;
    if (s_pitch > STEEPEST) s_pitch = STEEPEST;
    if (s_pitch < -STEEPEST) s_pitch = -STEEPEST;
    s_fov *= 1.0f - want.zoom * 0.04f;
    if (s_fov < FOV_LEAST) s_fov = FOV_LEAST;
    if (s_fov > FOV_MOST) s_fov = FOV_MOST;

    DogCamera *camera = scene->getCamera();
    camera->m_rot.m_x = s_pitch;
    camera->m_rot.m_y = s_yaw;
    camera->m_fov = s_fov;
    camera->m_dirty = 1;
    camera->transform();
    DogVector ahead, side;
    camera->getAxisZ(&ahead);
    camera->getAxisX(&side);
    DogVector way(PACE * (ahead.m_x * want.ahead + side.m_x * want.side), PACE * (ahead.m_y * want.ahead - want.up),
                  PACE * (ahead.m_z * want.ahead + side.m_z * want.side), 1.0f);
    const float length = sqrtf(way.m_x * way.m_x + way.m_y * way.m_y + way.m_z * way.m_z);
    if (length > 0.01f) {
        const float look = (length + WALL) / length;
        DogVector reach(way.m_x * look, way.m_y * look, way.m_z * look, 1.0f);
        DogModelHit hit;
        hit.m_node = -1;
        const float wall = sceneCollideSegment(scene, &hit, &s_at, &reach, -1);
        const DogVector next(s_at.m_x + way.m_x, s_at.m_y + way.m_y, s_at.m_z + way.m_z, 1.0f);
        const float x = next.m_x - s_was.pos.m_x, y = next.m_y - s_was.pos.m_y, z = next.m_z - s_was.pos.m_z;
        if (!(wall >= 0.0f && wall <= 1.0f) && x * x + y * y + z * z < FARTHEST * FARTHEST) s_at = next;
    }
    camera->m_pos.m_x = s_at.m_x;
    camera->m_pos.m_y = s_at.m_y;
    camera->m_pos.m_z = s_at.m_z;
    camera->m_dirty = 1;
    camera->transform();
    sceneTurnBillboards(scene);       // the flat trees and lights turn to it
    return 1;
}
