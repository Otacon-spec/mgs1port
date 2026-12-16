/* s19a_800CD7D4.c
 *
 * The 0x800CD7D4..0x800CDC6C blob holds the zako19 actor:
 *   0x800CD7D4 (263 insns) script driven init + reset of the work fields
 *   0x800CDBF4 ( 31 insns) NewZako19 factory
 *
 * Ported from the zako14 twin s14e_800C62E0 / NewZako14 and the zako10
 * twin s10a_800C9EE4 / NewZako10; the option letters, defaults and the
 * trailing reset block are taken from the retail s19a code.
 *
 * Work is zako10's layout (ZAKO10_WORK): PARAM is 14 bytes, so the
 * zako14 "param.damage" slot is padB84[0], VISION is at 0xB88 and the
 * tail members are 4 bytes below their zako14 comments.
 */

#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"
#include "include/strcode.h"
#include <stdio.h>

extern SVECTOR ZAKO14_NO_POINT;

/* zako10_d.c diagnostics; retail keeps them ahead of this object's strings. */
const char s10a_dword_800E3874[] = "Err Err Err  Set time Over\n";
const char s10a_dword_800E3890[] = "Err Err Err  Set Dir Over\n";

/* chase distance per watcher index */
int s19a_dword_800C3584[] = {
    3000, 4000, 7000, 8000, 8000, 8000, 8000, 8000,
};

/* zako10_d.c reaction times */
u_short s10a_dword_800C3468[] = {
    300, 15, 30, 60, 90, 0, 32001, 30000,
};

extern int  s19a_800CD308( Work *work, int name, int where );
extern void s19a_800CD048( Work *work );
extern void s19a_800CD590( void *a0 );
extern void s10a_800C9E0C( Work *work );
extern int  s19a_800D6558( Work *work );                  /* zako14 SetWorkID */
extern int  s10a_800CB370( Work *work, int idx );  /* 0x800D1BA8 */
extern int  s10a_800C9CC0( Work *work );
extern void s19a_800CD180( Work *work );

/* 0x800CD7D4 */
void s19a_800CD7D4( Work *work, int name, int where )
{
    char *opt;
    int   addr, i;

    s19a_800CD308( work, name, where );

    work->param.index = s19a_800D6558( work );
    if ( work->param.index < 0 )
    {
        printf( "Err not enough work !!\n" );
    }

    s10a_800C9E0C( work );

    work->param.root = 0;
    opt = GCL_GetOption( 'r' );
    if ( opt != NULL )
    {
        work->param.root = GCL_StrToInt( opt );
    }

    work->param.life = 192;
    opt = GCL_GetOption( 'l' );
    if ( opt != NULL )
    {
        work->param.life = GCL_StrToInt( opt );
    }

    work->param.faint = 7;
    opt = GCL_GetOption( 'f' );
    if ( opt != NULL )
    {
        work->param.faint = GCL_StrToInt( opt );
    }

    *(short *)&work->padB84[ 0 ] = 40;
    opt = GCL_GetOption( 'z' );
    if ( opt != NULL )
    {
        *(short *)&work->padB84[ 0 ] = GCL_StrToInt( opt );
    }

    work->param.blood = 65;
    opt = GCL_GetOption( 'b' );
    if ( opt != NULL )
    {
        work->param.blood = GCL_StrToInt( opt );
    }

    printf( " low[pory=%d\n", work->param.low_poly );

    work->param.g_flag = 255;
    opt = GCL_GetOption( 'g' );
    if ( opt != NULL )
    {
        work->param.g_flag = GCL_StrToInt( opt );
    }

    if ( work->param.blood == 90 )
    {
        work->param.g_flag = 0;
    }

    work->chase_dis = s19a_dword_800C3584[ work->param.index ];
    work->chase_index = work->param.index;

    work->param.next = 255;
    opt = GCL_GetOption( 'n' );
    if ( opt != NULL )
    {
        work->param.next = GCL_StrToInt( opt );
    }

    work->param.area = 'A';
    opt = GCL_GetOption( 'a' );
    if ( opt != NULL )
    {
        work->param.area = GCL_StrToInt( opt );
    }

    if ( work->param.area == 'S' )
    {
        s10a_800CB370( work, 1 );
    }

    work->scale = 4096;
    opt = GCL_GetOption( 's' );
    if ( opt != NULL )
    {
        work->scale += GCL_StrToInt( opt );
    }

    work->param.item = 1;

    if ( s10a_800C9CC0( work ) < 0 )
    {
        fprintf( 1, "watchar.c : action point Err\n" );
    }

    work->target = GM_AllocTarget();
    if ( work->target != NULL )
    {
        s19a_800CD180( work );
    }

    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;
    work->think4 = 0;
    work->count3 = 0;
    work->l_count = 0;
    work->t_count = 0;
    work->mark_time = 0;
    work->next_node = 0;
    work->search_flag = 0;
    work->act_status = 0;

    work->target_pos = work->nodes[ 0 ];
    work->target_addr = HZD_GetAddress( work->control.map->hzd, &work->target_pos, -1 );
    work->target_map = GM_CurrentMap;
    work->alert_level = 0;

    work->field_9E4 = 1;
    work->vision.range = 512;
    work->vision.facedir = 0;
    work->field_B94 = 0;
    work->pad.sound = 0;
    work->pad.time = 0;
    work->vision.length = ZAKO14_EYE_LENGTH;
    work->player_pos = ZAKO14_NO_POINT;
    work->subweapon = NULL;
    work->control.mov = work->nodes[ 0 ];
    work->field_C44 = 0;
    work->param.c_root = 0;
    work->param.c_next = work->param.next;

    for ( i = 0; i < 8; i++ )
    {
        work->modetime[ i ] = 0;
    }

    work->modetime[ 4 ] = 0xFF;
    work->modetime[ 7 ] = 0;

    GM_ConfigControlRadarparam( &work->control, 0, 512, ZAKO14_EYE_LENGTH, 0 );

    work->start_pos = work->nodes[ 0 ];
    work->start_map = GM_CurrentMap;

    addr = HZD_GetAddress( work->control.map->hzd, &work->control.mov, -1 );
    work->field_BE8 = addr;
    work->next_addr = addr;
    work->last_addr = addr;
    work->next_pos = work->start_pos;

    work->hom->flag = 0;
    work->alert_level = 0;
    GM_ConfigControlAttribute( &work->control, 0 );
    work->field_9E4 = 0;
    work->target->class = TARGET_AVAIL;
    work->field_C34 = 1;
    work->act_status = 0x10000000;
}

/* 0x800CDBF4 */
void *NewZako19( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, s19a_800CD048, s19a_800CD590, "zako19.c" );
        s19a_800CD7D4( work, name, where );
    }
    return (void *)work;
}
