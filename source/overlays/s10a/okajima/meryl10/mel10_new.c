#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "game/game.h"
#include "menu/menuman.h"
#include "include/linkvar.h"

extern void s12a_wolf2_800D37A8( void *work );
extern void wolf2_800D3D54( void *work );
extern void NewFadeInOut( int mode, int speed );
extern void s10a_800DD18C( void *work );
extern void s10a_800DD1AC( void *work );

SVECTOR s10a_800C37FC[ 2 ] = {
    {  500, 0, 1000, 0 },
    { -500, 0, 1000, 0 },
};
SVECTOR s10a_800C380C = { 500, 500, 500, 0 };

extern char wolf2_name[];

typedef struct _Mel10Work {
    GV_ACT   actor;
    int      where;
    CONTROL  control;
    OBJECT   body;
    char     pad188[ 0xE4 ];
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[ 17 ];
    SVECTOR  rots[ 32 ];
    MATRIX   light[ 2 ];
    TARGET  *target;
    TARGET  *target2;
    HOMING  *homing;
    MATRIX   mat;
    char     pad688[ 0x4 ];
    int      vy;
    char     pad690[ 0xC ];
    int      field_69C;
    char     pad6A0[ 0x10 ];
    int      field_6B0;
    SVECTOR  shadow_verts[ 4 ];
    DG_PRIM *prim;
    char     pad6D8[ 0x14 ];
    int      field_6EC;
    char     pad6F0[ 0x80 ];
    int      field_770;
    int      field_774;
    int      field_778;
    int      field_77C;
    int      field_780;
    int      field_784;
    int      field_788;
    int      field_78C;
    MENU_BAR_CONF bar;
    int      field_79C;
    int      field_7A0;
    int      field_7A4;
    int      field_7A8;
    int      field_7AC;
    int      field_7B0;
    int      field_7B4;
} Mel10Work;

int s10a_800DC488( char *opt, SVECTOR *out )
{
    int   count;
    char *res;

    count = 0;
    while ( ( res = GCL_NextStr() ) != NULL )
    {
        GCL_StrToSV( res, out );
        out++;
        count++;
    }
    return count;
}

void s10a_800DC4DC( char *opt, int *out )
{
    char *res;

    while ( ( res = GCL_NextStr() ) != NULL )
    {
        *out = GCL_StrToInt( res );
        out++;
    }
}

void s10a_800DC520( Mel10Work *work )
{
    SVECTOR  pos;
    SVECTOR  rot;
    SVECTOR  offset;
    SVECTOR  vecs[ 2 ];
    SVECTOR *verts;

    rot = work->control.rot;
    rot.vy -= 512;
    offset = DG_ZeroVector;
    offset.vz = -150;
    DG_SetPos2( &DG_ZeroVector, &rot );
    DG_PutVector( s10a_800C37FC, vecs, 2 );
    DG_PutVector( &offset, &offset, 1 );
    verts = work->shadow_verts;
    GV_SubVec3( &work->control.mov, &offset, &pos );

    verts[ 0 ].vx = pos.vx + vecs[ 0 ].vx;
    verts[ 3 ].vx = pos.vx - vecs[ 0 ].vx;
    verts[ 0 ].vz = pos.vz + vecs[ 0 ].vz;
    verts[ 3 ].vz = pos.vz - vecs[ 0 ].vz;
    verts[ 1 ].vx = pos.vx + vecs[ 1 ].vx;
    verts[ 2 ].vx = pos.vx - vecs[ 1 ].vx;
    verts[ 1 ].vz = pos.vz + vecs[ 1 ].vz;
    verts[ 2 ].vz = pos.vz - vecs[ 1 ].vz;
    verts[ 0 ].vy = verts[ 1 ].vy = verts[ 2 ].vy = verts[ 3 ].vy = pos.vy - work->control.height;
}

void s10a_800DC6AC( POLY_FT4 *poly, DG_TEX *tex )
{
    setPolyFT4( poly );
    setSemiTrans( poly, 1 );
    DG_SetPacketTexture4( poly, tex );
}

void s10a_800DC70C( Mel10Work *work )
{
    int now;
    int rest;

    work->field_7A0 = ( GM_SnakeMaxHealth * work->field_7A4 ) / 256;
    now = ( work->field_7A0 / 8 ) * 8;
    if ( now < 0 )
    {
        now = 0;
    }

    rest = work->field_79C;
    if ( rest < now )
    {
        rest = now;
    }

    MENU_DrawBar2( 40, rest, now, GM_SnakeMaxHealth, &work->bar );

    if ( now < rest )
    {
        work->field_79C -= 8;
    }
}

void s10a_800DC7D4( Mel10Work *work )
{
    MENU_BAR_CONF *bar;

    strcpy( &wolf2_name[ 16 ], "MERYL" );
    bar = &work->bar;
    bar->name = &wolf2_name[ 16 ];
    bar->left[ 0 ] = 0x1F;
    bar->left[ 1 ] = 0xBF;
    bar->left[ 2 ] = 0x5F;
    bar->right[ 0 ] = 0x1F;
    bar->right[ 1 ] = 0xBF;
    bar->right[ 2 ] = 0x5F;
    bar->height = 1;
}

void s10a_800DC844( Mel10Work *work )
{
    CONTROL *ctrl;

    if ( work->field_6EC != -1 )
    {
        if ( GM_GameOverTimer != 0 )
        {
            if ( work->field_7B0 == 0 )
            {
                work->field_7B0 = 1;
                GM_StreamPlayStop();
            }
        }
        if ( work->field_7B0 == 0 && GM_StreamStatus() == 1 )
        {
            GM_StreamPlayStop();
        }
    }

    ctrl = &work->control;
    GM_CurrentMap = work->where;
    s10a_800DC70C( work );

    if ( work->field_69C <= 256 - work->field_7A4 )
    {
        work->field_69C++;
        if ( work->field_7A8 != 0 )
        {
            work->field_69C = 255;
            work->field_79C = work->field_7A0 = ( GM_SnakeMaxHealth * work->field_7A4 ) / 256;
            work->target->vital = 1024;
        }
        else
        {
            work->field_7A0 = ( GM_SnakeMaxHealth * ( 256 - work->field_69C ) ) / 256;
            work->target->vital = 1024;
        }
    }

    s10a_800DD1AC( work );
    s10a_800DC520( work );

    if ( work->field_778 == 0 )
    {
        GM_ActControl( ctrl );
        GM_ActObject2( &work->body );
        if ( GM_CurrentItemId == IT_ThermG )
        {
            work->body.objs->flag |= DG_FLAG_AMBIENT;
        }
        else
        {
            work->body.objs->flag &= ~DG_FLAG_AMBIENT;
        }
        DG_GetLightMatrix2( &ctrl->mov, work->light );
    }

    if ( work->field_778 == 1 )
    {
        work->field_778 = 2;
    }
    if ( work->field_778 == 2 )
    {
        work->field_778 = 3;
        work->field_77C = 30;
        NewFadeInOut( 0, 20 );
    }
    if ( work->field_778 == 3 )
    {
        if ( work->field_77C-- < 0 )
        {
            GV_DestroyActor( &work->actor );
        }
    }
}

int s10a_800DCA7C( Mel10Work *work, int name, int where )
{
    CONTROL *ctrl;
    char    *opt;
    OBJECT  *body;
    DG_PRIM *prim;
    DG_TEX  *tex;
    HOMING  *homing;

    ctrl = &work->control;
    work->where = where;
    GM_CurrentMap = where;
    work->field_7B4 = 0;

    if ( GM_InitControl( ctrl, name, where ) < 0 )
    {
        return -1;
    }

    GM_ConfigControlAttribute( ctrl, 5 );
    GM_ConfigControlHazard( ctrl, -1, -2, -1 );
    GM_ConfigControlInterp( ctrl, 4 );

    opt = GCL_GetOption( 'm' );
    if ( opt != NULL )
    {
        work->field_7A8 = GCL_StrToInt( opt );
    }
    else
    {
        work->field_7A8 = 0;
    }

    opt = GCL_GetOption( 'h' );
    if ( opt != NULL )
    {
        work->field_7A4 = GCL_StrToInt( opt );
    }
    else
    {
        work->field_7A4 = 128;
    }

    opt = GCL_GetOption( 'c' );
    if ( opt != NULL )
    {
        work->field_7AC = GCL_StrToInt( opt );
    }
    else
    {
        work->field_7AC = 10;
    }

    opt = GCL_GetOption( 'p' );
    if ( opt != NULL )
    {
        s10a_800DC488( opt, &work->control.mov );
    }

    opt = GCL_GetOption( 'd' );
    if ( opt != NULL )
    {
        s10a_800DC488( opt, &work->control.turn );
        work->control.rot = work->control.turn;
    }

    opt = GCL_GetOption( 'v' );
    if ( opt != NULL )
    {
        s10a_800DC4DC( opt, &work->field_6EC );
    }
    else
    {
        work->field_6EC = -1;
    }

    opt = GCL_GetOption( 'n' );
    if ( opt != NULL )
    {
        work->field_780 = GCL_StrToInt( opt );
    }

    opt = GCL_GetOption( 'o' );
    if ( opt != NULL )
    {
        work->field_784 = GCL_StrToInt( opt );
    }
    else
    {
        work->field_784 = -1;
    }

    opt = GCL_GetOption( 'a' );
    if ( opt != NULL )
    {
        work->field_788 = GCL_StrToInt( opt );
    }
    else
    {
        work->field_788 = -1;
    }

    opt = GCL_GetOption( 'b' );
    if ( opt != NULL )
    {
        work->field_78C = GCL_StrToInt( opt );
    }
    else
    {
        work->field_78C = -1;
    }

    body = &work->body;
    GM_InitObject( body, GV_StrCode( "mel_wlf" ), 0x22D, GV_StrCode( "mel10ad" ) );
    GM_ConfigObjectJoint( body );
    GM_ConfigMotionControl( body, &work->m_ctrl, GV_StrCode( "mel10ad" ), work->m_segs1, NULL, ctrl, work->rots );
    GM_ConfigObjectLight( body, work->light );

    s10a_800DD18C( work );
    s10a_800DC520( work );

    prim = GM_MakePrim( DG_PRIM_POLY_FT4, 1, work->shadow_verts, NULL );
    work->prim = prim;
    if ( prim == NULL )
    {
        return -1;
    }

    tex = DG_GetTexture( GV_StrCode( "shadow" ) );
    if ( tex == NULL )
    {
        return -1;
    }

    s10a_800DC6AC( prim->packs[ 0 ], tex );
    s10a_800DC6AC( prim->packs[ 1 ], tex );

    ( (POLY_FT4 *)prim->packs[ 0 ] )->r0 = 0x32;
    ( (POLY_FT4 *)prim->packs[ 0 ] )->g0 = 0x32;
    ( (POLY_FT4 *)prim->packs[ 0 ] )->b0 = 0x32;
    ( (POLY_FT4 *)prim->packs[ 1 ] )->r0 = 0x32;
    ( (POLY_FT4 *)prim->packs[ 1 ] )->g0 = 0x32;
    ( (POLY_FT4 *)prim->packs[ 1 ] )->b0 = 0x32;

    NewFadeInOut( 1, 20 );

    work->field_778 = 0;
    work->field_77C = 0;
    work->field_770 = 0;
    work->field_774 = 0;
    work->field_6B0 = 0;

    homing = GM_AllocHomingTarget( &work->mat, ctrl );
    work->homing = homing;
    homing->flag = 1;
    work->field_7B0 = 0;

    return 0;
}

void s10a_800DCE18( Mel10Work *work )
{
    DG_PRIM *prim;

    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );

    prim = work->prim;
    if ( prim != NULL )
    {
        DG_DequeuePrim( prim );
        DG_FreePrim( prim );
    }

    GM_FreeTarget( work->target );
    GM_FreeTarget( work->target2 );
    GM_FreeHomingTarget( work->homing );
}

int s10a_800DCE94( Mel10Work *work )
{
    TARGET *target;

    target = GM_AllocTarget();
    work->target = target;
    if ( target == NULL )
    {
        return -1;
    }

    GM_SetTarget( target, 0x15, PLAYER_SIDE, &s10a_800C380C );
    GM_SetPowerTarget( target, POWER_DECREASE, -1, GM_SnakeMaxHealth, 0xFF, &DG_ZeroVector );
    GM_MoveTarget( target, &work->control.mov );

    target = GM_AllocTarget();
    work->target2 = target;
    if ( target == NULL )
    {
        return -1;
    }

    GM_SetTarget( target, 0x15, ENEMY_SIDE, &s10a_800C380C );
    GM_SetPowerTarget( target, POWER_DECREASE, -1, GM_SnakeMaxHealth, 0xFF, &DG_ZeroVector );
    GM_MoveTarget( target, &work->control.mov );

    return 0;
}

int s10a_800DCFAC( void *work, int name, int where )
{
    if ( s10a_800DCA7C( work, name, where ) < 0 )
    {
        return -1;
    }
    return 0;
}

void *NewBloodyMeryl( int name, int where, int argc, char **argv )
{
    char   *work;
    SVECTOR pos;

    work = (char *)GV_NewActor( 4, 0x7B8 );
    if ( work != NULL )
    {
        GV_SetNamedActor( (GV_ACT *)work, s10a_800DC844, s10a_800DCE18, "mel10.c" );
        if ( s10a_800DCFAC( work, name, where ) < 0 )
        {
            GV_DestroyActor( (GV_ACT *)work );
            return NULL;
        }
        if ( s10a_800DCE94( (Mel10Work *)work ) < 0 )
        {
            return NULL;
        }
        pos = ( *(TARGET **)( work + 0x65C ) )->center;
        pos.vy += 300;
        DG_SetPos2( &pos, &DG_ZeroVector );
        ReadRotMatrix( (MATRIX *)( work + 0x668 ) );
        if ( *(int *)( work + 0x7A8 ) == 0 )
        {
            *(int *)( work + 0x79C ) = GM_SnakeMaxHealth;
        }
        s10a_800DC7D4( work );
        s10a_800DC70C( work );
    }
    return (void *)work;
}

void s10a_800DD0FC( Mel10Work *work )
{
    CONTROL *ctrl;

    work->target->class = 0x15;
    ctrl = &work->control;
    ctrl->height = *(short *)( (char *)work + 0xB8 );
    *(short *)( (char *)ctrl + 0x36 ) = GV_NearExp2( *(short *)( (char *)ctrl + 0x36 ), 450 );

    if ( work->vy < 0 && *( (signed char *)ctrl + 0x57 ) != 0 )
    {
        work->vy = 0;
    }
    work->vy -= 16;
    ctrl->step.vy = work->vy;
}

void s10a_800DD18C( void *work )
{
    wolf2_800D3D54( work );
}

void s10a_800DD1AC( void *work )
{
    s12a_wolf2_800D37A8( work );
    s10a_800DD0FC( (Mel10Work *)work );
}
