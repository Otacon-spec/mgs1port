#include "common.h"

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "linkvar.h"
#include "psxdefs.h"

/*---------------------------------------------------------------------------*/
/* mg_hatch.c part 2
 *
 * Canonical overlay image base: 0x800C3208.
 * This file covers 0x800E32B4 .. 0x800E3BA8 (six functions of the module).
 */

extern int     amissile_alive_8009F490;
extern SVECTOR svector_8009F494;
extern int     dword_8009F49C;

/* overlay .data wall description tables */
extern char s17a_800C5438[];
extern char s17a_800C5470[];
extern char s17a_800C54A8[];

SVECTOR s17a_800C556C[] = {
    { -3500, 0, -3600, 3000 },
    { -3500, 0, -600, 3000 },
    { -1000, 0, 400, 3000 },
    { -500, 0, 3900, 3000 },
    { 500, 0, 3900, 3000 },
    { 1000, 0, 400, 3000 },
    { 3500, 0, -600, 3000 },
    { 3200, 0, -3600, 3000 },
};
SVECTOR s17a_800C55AC[] = {
    { -2000, 0, -3700, 3000 },
    { -2000, 0, 2300, 3000 },
    { 2000, 0, 2300, 3000 },
    { 2000, 0, -3700, 3000 },
};
SVECTOR s17a_800C55CC[] = {
    { -500, 0, -1000, 3000 },
    { -500, 0, 3500, 3000 },
    { 2000, 0, 3500, 3000 },
    { 2500, 0, 2500, 3000 },
    { 1000, 0, -1000, 3000 },
};
SVECTOR s17a_800C55F4[] = {
    { -850, 0, -3000, 3000 },
    { -350, 0, 14000, 3000 },
    { 150, 0, 14000, 3000 },
    { 650, 0, -3000, 3000 },
};
SVECTOR s17a_800C5614[] = {
    { -1050, 0, -1500, 3000 },
    { -1050, -2000, 6000, 3000 },
    { 950, -2000, 6000, 3000 },
    { 950, 0, -1500, 3000 },
};
SVECTOR s17a_800C5634[] = {
    { -1050, -2000, -3500, 1000 },
    { -1050, -3000, 4000, 1000 },
    { 950, -3000, 4000, 1000 },
    { 950, -2000, -3500, 1000 },
};
SVECTOR s17a_800C5654[] = {
    { 1050, 1000, -1500, 3000 },
    { 1050, -2000, 6000, 3000 },
    { -950, -2000, 6000, 3000 },
    { -950, 1000, -1500, 3000 },
};
SVECTOR s17a_800C5674[] = {
    { 1050, -2000, -3500, 1000 },
    { 1050, -3000, 4000, 1000 },
    { -950, -3000, 4000, 1000 },
    { -950, -2000, -3500, 1000 },
};
SVECTOR s17a_800C5694[] = {
    { 500, -200, 500, 0 },
    { -500, -200, 500, 0 },
    { -500, -200, -1500, 0 },
    { 500, -200, -1500, 0 },
};
SVECTOR s17a_800C56B4[] = {
    { 500, -200, 500, 0 },
    { -500, -200, 500, 0 },
    { -500, -200, -1500, 0 },
    { 500, -200, -1500, 0 },
};

SVECTOR s17a_800C56D4 = { 0, 0, 0, 0 };
SVECTOR s17a_800C56DC = { 0, 0, 0, 0 };

extern CONTROL *GM_PlayerControl;

extern void s17a_800E4C98( MATRIX *m0, MATRIX *m1, MATRIX *m2 );

/*---------------------------------------------------------------------------*/

typedef struct _MghWall                  /* 0x1C */
{
    SVECTOR pos;                         /* 0x00 */
    SVECTOR vec;                         /* 0x08 */
    SVECTOR rot;                         /* 0x10 */
    int     index;                       /* 0x18 */
} MghWall;

typedef struct _MghScrEntry              /* 0x24 */
{
    SVECTOR *vec;                        /* 0x00 */
    MATRIX   mat;                        /* 0x04 */
} MghScrEntry;

typedef struct _MghSound
{
    char    pad_00[ 0xB8 ];
    u_short field_B8;
    u_short pad_BA;
    u_short field_BC;
    u_short pad_BE;
    u_short field_C0;
} MghSound;

typedef struct _MghWork
{
    char      pad_000[ 0x9C ];
    OBJECT    body[ 3 ];                 /* 0x09C */
    char      pad_348[ 0x1794 - 0x348 ];
    MghSound *field_1794;                /* 0x1794 */
    char      pad_1798[ 0x196C - 0x1798 ];
    int       field_196C;                /* 0x196C */
    char      pad_1970[ 0x1980 - 0x1970 ];
    int       field_1980;                /* 0x1980 */
    int       field_1984;                /* 0x1984 */
    int       field_1988;                /* 0x1988 */
    char      pad_198C[ 0x1A2C - 0x198C ];
    SVECTOR   field_1A2C;                /* 0x1A2C */
} MghWork;

void s17a_800E3BA8( MghWork *work, int action );

/*---------------------------------------------------------------------------*/


void s17a_800E3678( HZD_SEG *seg, SVECTOR *vec, SVECTOR *src, int n )
{
    SVECTOR *v;
    SVECTOR *next;
    int      i;

    v = vec;

    for ( i = n; i > 0; i-- )
    {
        *v = *src;
        src++;
        v++;
    }

    DG_PutVector( vec, vec, n );

    v = vec;
    next = vec + 1;

    for ( i = n; i > 0; i-- )
    {
        if ( i == 1 )
        {
            next = vec;
        }

        seg->p1.x = v->vx;
        seg->p1.z = v->vz;
        seg->p1.y = v->pad;
        seg->p1.h = 2000;

        seg->p2.x = next->vx;
        seg->p2.z = next->vz;
        seg->p2.y = next->pad;
        seg->p2.h = 2000;

        v++;
        next++;
        seg++;
    }
}

void s17a_800E377C( HZD_SEG *seg, HZD_SEG *in, int n )
{
    int i;

    for ( i = n; i > 0; i-- )
    {
        HZD_SetDynamicSegment( seg, in );
        seg++;
        in++;
    }
}

void s17a_800E37D4( MghWork *work, HZD_SEG *seg )
{
    DG_SetPos( &work->body[ 0 ].objs->objs[ 2 ].world );
    s17a_800E3678( getScratchAddr2( HZD_SEG, 0x40 ),
                   getScratchAddr2( SVECTOR, 0 ), s17a_800C556C, 8 );
    s17a_800E377C( getScratchAddr2( HZD_SEG, 0x40 ), seg, 8 );
    seg += 8;

    DG_SetPos( &work->body[ 0 ].objs->objs[ 4 ].world );
    s17a_800E3678( getScratchAddr2( HZD_SEG, 0x40 ),
                   getScratchAddr2( SVECTOR, 0 ), s17a_800C55AC, 4 );
    s17a_800E377C( getScratchAddr2( HZD_SEG, 0x40 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 0 ].objs->objs[ 6 ].world );
    s17a_800E3678( getScratchAddr2( HZD_SEG, 0x40 ),
                   getScratchAddr2( SVECTOR, 0 ), s17a_800C55CC, 5 );
    s17a_800E377C( getScratchAddr2( HZD_SEG, 0x40 ), seg, 5 );
    seg += 5;

    DG_SetPos( &work->body[ 0 ].objs->objs[ 8 ].world );
    s17a_800E3678( getScratchAddr2( HZD_SEG, 0x40 ),
                   getScratchAddr2( SVECTOR, 0 ), s17a_800C55F4, 4 );
    s17a_800E377C( getScratchAddr2( HZD_SEG, 0x40 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 1 ].objs->objs[ 1 ].world );
    s17a_800E3678( getScratchAddr2( HZD_SEG, 0x40 ),
                   getScratchAddr2( SVECTOR, 0 ), s17a_800C5614, 4 );
    s17a_800E377C( getScratchAddr2( HZD_SEG, 0x40 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 1 ].objs->objs[ 7 ].world );
    s17a_800E3678( getScratchAddr2( HZD_SEG, 0x40 ),
                   getScratchAddr2( SVECTOR, 0 ), s17a_800C5634, 4 );
    s17a_800E377C( getScratchAddr2( HZD_SEG, 0x40 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 2 ].objs->objs[ 1 ].world );
    s17a_800E3678( getScratchAddr2( HZD_SEG, 0x40 ),
                   getScratchAddr2( SVECTOR, 0 ), s17a_800C5654, 4 );
    s17a_800E377C( getScratchAddr2( HZD_SEG, 0x40 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 2 ].objs->objs[ 7 ].world );
    s17a_800E3678( getScratchAddr2( HZD_SEG, 0x40 ),
                   getScratchAddr2( SVECTOR, 0 ), s17a_800C5674, 4 );
    s17a_800E377C( getScratchAddr2( HZD_SEG, 0x40 ), seg, 4 );
}

void s17a_800E39FC( HZD_SEG *seg, SVECTOR *vec, SVECTOR *src, int n )
{
    SVECTOR *v;
    SVECTOR *next;
    int      i;

    v = vec;

    for ( i = n; i > 0; i-- )
    {
        *v = *src;
        src++;
        v++;
    }

    DG_PutVector( vec, vec, n );

    v = vec;
    next = vec + 1;

    for ( i = n; i > 0; i-- )
    {
        if ( i == 1 )
        {
            next = vec;
        }

        seg->p1.x = v->vx;
        seg->p1.z = v->vz;
        seg->p1.y = v->vy;
        seg->p1.h = 3000;

        seg->p2.x = next->vx;
        seg->p2.z = next->vz;
        seg->p2.y = next->vy;
        seg->p2.h = 3000;

        v++;
        next++;
        seg++;
    }
}

void s17a_800E3B00( MghWork *work, HZD_SEG *seg )
{
    DG_SetPos( &work->body[ 1 ].objs->objs[ 8 ].world );
    s17a_800E39FC( getScratchAddr2( HZD_SEG, 0x40 ),
                   getScratchAddr2( SVECTOR, 0 ), s17a_800C5694, 4 );
    s17a_800E377C( getScratchAddr2( HZD_SEG, 0x40 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 2 ].objs->objs[ 8 ].world );
    s17a_800E39FC( getScratchAddr2( HZD_SEG, 0x40 ),
                   getScratchAddr2( SVECTOR, 0 ), s17a_800C56B4, 4 );
    s17a_800E377C( getScratchAddr2( HZD_SEG, 0x40 ), seg, 4 );
}

void s17a_800E3BA8( MghWork *work, int action )
{
    SVECTOR pos;
    int     se;
    int     act;

    if ( ( action == 2 ) && ( work->field_1980 != action ) &&
         ( work->field_196C >= 3 ) )
    {
        se = GV_RandU( 2 ) ? 0x80 : 0x81;
        pos.vx = work->field_1794->field_B8;
        pos.vy = work->field_1794->field_BC;
        pos.vz = work->field_1794->field_C0;
        GM_SeSetMode( &pos, se, 1 );
    }

    work->field_1980 = action;
    work->field_1984 = 0xFF;
    act = action;
    if ( work->field_1988 )
    {
        if ( work->field_1980 == 2 )
        {
            work->field_1980 = 1;
            work->field_1984 = 0xFF;
        }
    }
}
