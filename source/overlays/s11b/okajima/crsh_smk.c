#include "game/game.h"
#include "libgv/libgv.h"

void AN_Unknown_800D6F6C(SVECTOR *pos);
void AN_Unknown_800D7028(SVECTOR *pos, int num);
void AN_Unknown_800D70E4(SVECTOR *pos, char r, char g, char b);
void *NewSpark2_800CA714(MATRIX *world);

typedef struct _Work
{
    GV_ACT actor;
    int map;
    SVECTOR origin;
    int smoke_index;
    int mode;
    int type;
    int life;
    int frame;
    SVECTOR velocity[4];
    SVECTOR position[4];
    char pad_80[0x80];
    unsigned char r, g, b, pad_103;
} Work;

static void Act(Work *work)
{
    MATRIX matrix;
    SVECTOR rot;
    int i;

    GM_CurrentMap = work->map;
    for (i = 0; i < 4; i++)
    {
        work->velocity[i].vy -= 15;
        work->position[i].vx += work->velocity[i].vx;
        work->position[i].vy += work->velocity[i].vy;
        work->position[i].vz += work->velocity[i].vz;
        switch (work->mode)
        {
        case 0:
            AN_Unknown_800D6F6C(&work->position[i]);
            break;
        case 1:
            AN_Unknown_800D7028(&work->position[i], work->smoke_index);
            break;
        case 2:
            AN_Unknown_800D70E4(&work->position[i], work->r, work->g, work->b);
            break;
        }
        switch (work->type)
        {
        case 2:
        case 3:
            if (GV_RandU(16) == 0 || work->life == 0)
            {
                rot.vx = GV_RandU(2048);
                rot.vy = GV_RandU(4096);
                rot.vz = 0;
                DG_SetPos2(&work->position[i], &rot);
                ReadRotMatrix(&matrix);
                NewSpark2_800CA714(&matrix);
            }
        }
    }
    if (--work->life < 0)
    {
        GV_DestroyActor(&work->actor);
    }
    if ((work->life & 1) == 0)
    {
        work->frame++;
    }
}

static void Die(Work *work)
{
}

static int GetResources(Work *work, SVECTOR *pos, SVECTOR *rot,
                       int scale, int smoke_index, int mode, int type,
                       unsigned char r, unsigned char g, unsigned char b)
{
    SVECTOR speed;
    SVECTOR spin;
    int life;
    int i;

    work->map = GM_CurrentMap;
    work->type = type;
    life = 15;
    switch (type)
    {
    case 0:
    case 2:
        life = 15;
        break;
    case 1:
    case 3:
        life = 30;
        break;
    }
    work->origin = *pos;
    spin = DG_ZeroVector;
    for (i = 0; i < 4; i++)
    {
        speed.vx = 0;
        speed.vy = GV_RandU(256) + 128;
        speed.vz = (scale * (GV_RandU(2048) + 2048) / life) / 4096;
        spin.vy = GV_RandU(4096);
        DG_SetPos2(&DG_ZeroVector, &spin);
        DG_PutVector(&speed, &speed, 1);
        DG_SetPos2(&DG_ZeroVector, rot);
        DG_PutVector(&speed, &work->velocity[i], 1);
        work->position[i] = work->origin;
    }
    work->smoke_index = smoke_index;
    work->mode = mode;
    work->r = r;
    work->g = g;
    work->b = b;
    work->life = life;
    work->frame = 0;
    return 0;
}

void *NewCrashSmoke(SVECTOR *pos, SVECTOR *rot, int scale, int smoke_index,
                    int mode, int type, unsigned char r, unsigned char g, unsigned char b)
{
    Work *work;
    work = GV_NewActor(4, sizeof(Work));
    if (work)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "crsh_smk.c");
        GetResources(work, pos, rot, scale, smoke_index, mode, type, r, g, b);
    }
    return work;
}
