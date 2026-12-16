#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "game/game.h"
#include "include/linkvar.h"

extern UnkCameraStruct2 gUnkCameraStruct2_800B7868;
extern void             NewRifleSightFast( void );

typedef struct _Demo10aWork {
    GV_ACT  actor;
    int     name;
    int     where;
    SVECTOR pos;
    SVECTOR target;
    SVECTOR eye;
    char    pad40[ 0x10 ];
    int     field_50;
    int     item;
    int     weapon;
    int     proc;
} Demo10aWork;

void s10a_800D5F78( SVECTOR *a, SVECTOR *b, int speed )
{
    a->vx = ( a->vx * ( speed - 1 ) + b->vx ) / speed;
    a->vy = ( a->vy * ( speed - 1 ) + b->vy ) / speed;
    a->vz = ( a->vz * ( speed - 1 ) + b->vz ) / speed;
}

void s10a_800D6060( Demo10aWork *work )
{
    SVECTOR eye;
    SVECTOR center;
    SVECTOR pos;

    GV_PadData[ 0 ].status &= ~PAD_UP;
    GV_PadData[ 0 ].press = GV_PadData[ 0 ].status;
    GV_PadData[ 1 ].status &= ~PAD_UP;
    GV_PadData[ 1 ].press = GV_PadData[ 1 ].status;

    pos.vy = work->eye.vy + ( rsin( GV_Time * 64 ) - rsin( GV_Time * 31 ) / 2 - rsin( GV_Time * 180 ) / 2 ) / 32;
    pos.vx = work->eye.vx + ( rsin( GV_Time * 23 ) - rsin( GV_Time * 45 ) / 2 - rsin( GV_Time * 139 ) / 2 ) / 32;
    pos.vz = work->eye.vz;

    eye = work->pos;
    center.vx = eye.vx + ( pos.vx - eye.vx ) / 8;
    center.vy = eye.vy + ( pos.vy - eye.vy ) / 8;
    center.vz = eye.vz + ( pos.vz - eye.vz ) / 8;

    DG_LookAt( DG_Chanl( 0 ), &eye, &center, 5000 );

    GM_Camera.interp_mode = 0;
    GM_Camera.zoom = 5000;

    gUnkCameraStruct2_800B7868.position = eye;
    gUnkCameraStruct2_800B7868.target = center;
}

void s10a_800D62F0( Demo10aWork *work )
{
    GM_CurrentMap = work->where;

    if ( GV_Time % 60 == 0 )
    {
        GM_SeSet2( 0, 63, 0x87 );
    }

    if ( work->field_50 == 0 )
    {
        work->item = GM_CurrentItemId;
        work->weapon = GM_CurrentWeaponId;

        if ( GM_CurrentItemId == 1 || GM_CurrentItemId == 12 || GM_CurrentItemId == 5 || GM_CurrentItemId == 6 )
        {
            GM_CurrentItemId = -1;
        }

        if ( GM_CurrentWeaponId == 9 || GM_CurrentWeaponId == 4 )
        {
            GM_CurrentWeaponId = -1;
        }

        work->eye = GM_PlayerPosition;
        work->eye.vy += 10000;
        work->target = work->eye;
    }
    else if ( work->field_50 < 20 )
    {
        work->target = GM_PlayerPosition;
        s10a_800D5F78( &work->eye, &work->target, 16 );
    }
    else if ( work->field_50 < 100 )
    {
        work->target = GM_PlayerPosition;
        s10a_800D5F78( &work->eye, &work->target, 8 );
    }
    else if ( work->field_50 < 190 )
    {
        work->target.vx = 1000;
        work->target.vy = -29000;
        work->target.vz = 20500;
        s10a_800D5F78( &work->eye, &work->target, 8 );
    }
    else
    {
        GV_DestroyActor( &work->actor );
    }

    s10a_800D6060( work );
    work->field_50++;
}

void s10a_800D6534( Demo10aWork *work )
{
    GM_GameStatus &= ~0x10000000;

    if ( work->weapon == 9 || work->weapon == 4 )
    {
        GM_CurrentWeaponId = work->weapon;
    }

    if ( work->item == 1 || work->item == 12 || work->item == 5 || work->item == 6 )
    {
        GM_CurrentItemId = work->item;
    }

    GCL_ForceExecProc( work->proc, NULL );
}

int s10a_800D65CC( Demo10aWork *work, int name, int where )
{
    char *opt;

    work->name = name;
    work->where = where;
    GM_CurrentMap = where;

    opt = GCL_GetOption( 'p' );
    if ( opt != NULL )
    {
        work->proc = GCL_StrToInt( opt );
    }

    work->pos.vy = -28000;
    work->field_50 = 0;
    work->pos.vx = 0;
    work->pos.vz = -23000;

    NewRifleSightFast();

    GM_GameStatus |= 0x10000000;
    GM_GameStatus |= 0x004A0000;
    return 0;
}

void *New10aDemo( int name, int where, int argc, char **argv )
{
    Demo10aWork *work;

    work = (Demo10aWork *)GV_NewActor( 4, sizeof( Demo10aWork ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, s10a_800D62F0, s10a_800D6534, "10a_demo.c" );
        if ( s10a_800D65CC( work, name, where ) < 0 )
        {
            GV_DestroyActor( &work->actor );
            return NULL;
        }
    }
    return (void *)work;
}
