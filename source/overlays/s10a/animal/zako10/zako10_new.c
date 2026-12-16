#include <stdio.h>
#include "game/game.h"
#include "libgcl/libgcl.h"
#include "zako10.h"

extern void s10a_800C974C( Work *work );
extern void s10a_800C9884( Work *work );
extern void s10a_800C9A0C( Work *work, int name, int where );
extern void s10a_800C9CA0( Work *work );
extern int  s10a_800C9CC0( Work *work );
extern int  s10a_800C9E0C( Work *work );
extern void s10a_800CB370( Work *work, int index );
extern int  s10a_800CE154( Work *work );

extern char    s10a_800E38AC[];
extern char    s10a_800E38C4[];
extern char    s10a_800E38D4[];
extern char    s10a_800E38F4[];
extern SVECTOR ZAKO14_NO_POINT;
extern int     s10a_dword_800C3448[];

void s10a_800C9EE4( Work *work, int name, int where )
{
    char *opt;
    int   addr, i;

    s10a_800C9A0C( work, name, where );

    work->param.index = s10a_800CE154( work );
    if ( work->param.index < 0 )
    {
        printf( s10a_800E38AC );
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

    work->param.blood = 65;
    opt = GCL_GetOption( 'b' );
    if ( opt != NULL )
    {
        work->param.blood = GCL_StrToInt( opt );
    }

    printf( s10a_800E38C4, work->param.low_poly );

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

    work->chase_dis = s10a_dword_800C3448[ work->param.index ];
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
        fprintf( 1, s10a_800E38D4 );
    }

    work->target = GM_AllocTarget();
    if ( work->target != NULL )
    {
        s10a_800C9884( work );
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
    work->param.c_root = 0;
    work->param.c_next = work->param.next;

    for ( i = 0; i < 8; i++ )
    {
        work->modetime[ i ] = 0;
    }

    work->modetime[ 4 ] = 0xFF;
    work->modetime[ 7 ] = 0;

    GM_ConfigControlRadarparam( &work->control, 0, 512, (u_short)ZAKO14_EYE_LENGTH, 0 );

    work->start_pos = work->nodes[ 0 ];
    work->start_map = GM_CurrentMap;

    addr = HZD_GetAddress( work->control.map->hzd, &work->control.mov, -1 );
    work->field_BE8 = addr;
    work->next_addr = addr;
    work->last_addr = addr;
    work->next_pos = work->start_pos;

    ( *(int **)( (char *)work + 0x9DC ) )[ 2 ] = 0;
    work->alert_level = 0;
    GM_ConfigControlAttribute( &work->control, 0 );
    work->field_9E4 = 0;
    work->target->class = 1;
    work->field_C34 = 1;
    work->act_status = 0x10000000;
}

void *NewZako10( int name, int where, int argc, char **argv )
{
    Work *work;

    work = (Work *)GV_NewActor( 4, 0xC3C );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, s10a_800C974C, s10a_800C9CA0, s10a_800E38F4 );
        s10a_800C9EE4( work, name, where );
    }
    return (void *)work;
}

int s10a_800CA358( Work *work )
{
    return 0;
}
