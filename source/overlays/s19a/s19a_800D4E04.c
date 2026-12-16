#include "common.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"

extern CONTROL  *GM_WhereList[ 96 ];
extern int       fprintf( int, const char *, ... );

extern COMMANDER ZAKO14Command;
extern TOP       ZAKO14TOPCOMMAND;
extern int       ZAKO14_GameFlag;
extern int       ZAKO14_PlayerAddress;
extern int       ZAKO14_PlayerMap;
extern SVECTOR   ZAKO14_PlayerPosition;

extern void CleanAsiato( void );

/*
 * Head of this TU's .rdata (0x800E01D0): the eyeflash texture name, which
 * the s19a build of the think code no longer references, then the route
 * change message.  Both precede the switch tables emitted for this file.
 */
const char s19a_aKirari01_800E01D0[] = "kirari01";
const char s19a_aRootChange_800E01DC[] = " Root Change !!\n";

extern void s10a_800CC448( Work *work );
extern void s10a_800CC480( Work *work );
extern void s10a_800CC4C8( Work *work );
extern void s19a_800D3BE4( Work *work );
extern void s19a_800D3C6C( Work *work );
extern void s19a_800D3CCC( Work *work );
extern void s19a_800D3CE4( Work *work );
extern void s19a_800D3CFC( Work *work );
extern void s19a_800D3D6C( Work *work );
extern void s19a_800D3DD8( Work *work );
extern void s19a_800D3E9C( Work *work );
extern void s19a_800D3EB4( Work *work );
extern void s19a_800D3F70( Work *work );
extern void s19a_800D3F88( Work *work );
extern int  s19a_800D3FC0( Work *work );
extern int  s19a_800D4060( Work *work );
extern void s19a_800D40CC( Work *work );
extern int  s19a_800D40E8( Work *work );
extern int  s10a_800CCC58( Work *work );
extern int  s19a_800D4438( Work *work );
extern int  s19a_800D4530( Work *work );
extern int  s19a_800D4580( Work *work );
extern int  s19a_800D46B8( Work *work );
extern int  s19a_800D4728( Work *work );
extern int  s19a_800D479C( Work *work );
extern int  s19a_800D480C( Work *work );
extern int  s19a_800D4854( Work *work );
extern int  s19a_800D48D0( Work *work );
extern int  s19a_800D48E0( Work *work );
extern int  s03d_800D3184( Work *work );
extern int  s14e_800CD0FC( Work *work, int r );
extern int  s19a_800D49E8( SVECTOR *a, SVECTOR *b, int r );
extern int  s19a_800D4A3C( Work *work );
extern int  s19a_800D4A88( Work *work );
extern int  s19a_800D4AF8( Work *work );
extern int  s14e_800CD184( Work *work );
extern int  s14e_800CD218( Work *work );
extern int  s19a_800D4C7C( Work *work );
extern int  s19a_800D4CD8( Work *work );
extern int  s19a_800D4D3C( Work *work );
extern int  s14e_800CD4A8( Work *work );

void s19a_800D65D4( void );
void s19a_800D6620( void );

int s19a_800D4E04( Work *work )
{
    work->pad.press |= 0x10000;
    work->pad.dir = work->sn_dir;

    if ( (unsigned char)work->param.next == 255 )
    {
        if ( work->count3 == 16 )
        {
            work->count3 += GV_RandU( 14 );
        }

        if ( (unsigned int)work->count3 >= 33 )
        {
            if ( work->sn_dis < 6500 && work->vision.pad == 2 )
            {
                if ( work->sn_dis < 1000 )
                {
                    if ( !( GM_PlayerStatus & 0x1060 ) )
                    {
                        return 20;
                    }
                    return 16;
                }
                return 16;
            }
        }
    }
    else
    {
        if ( work->sn_dis < 6500 && work->vision.pad == 2 && ( work->count3 & 1 ) )
        {
            if ( work->sn_dis < 1000 )
            {
                if ( !( GM_PlayerStatus & 0x1060 ) )
                {
                    return 20;
                }
                return 21;
            }
            return 21;
        }
    }

    work->count3++;
    return 0;
}

int s19a_800D4F38( Work *work )
{
    switch ( work->think4 )
    {
    case 2:
        if ( s19a_800D3FC0( work ) )
        {
            work->think4 = 3;
            work->count3 = 0;
        }
        break;
    case 3:
        if ( s19a_800D4060( work ) )
        {
            work->think4 = 2;
            work->count3 = 0;
        }
        break;
    }

    return 0;
}

int s19a_800D4FB4( Work *work )
{
    switch ( work->think4 )
    {
    case 2:
        if ( s19a_800D3FC0( work ) )
        {
            work->think4 = 0;
            work->count3 = 0;
            s10a_800CC480( work );
        }
        break;
    case 0:
        if ( s03d_800D3184( work ) )
        {
            work->think4 = 2;
            work->count3 = 0;
        }
        break;
    }

    return 0;
}

void s19a_800D5030( Work *work )
{
    if ( work->think3 == 3 )
    {
        if ( s19a_800D40E8( work ) )
        {
            s10a_800CC448( work );
            work->next_node = work->n_nodes - 1;
            s19a_800D3CCC( work );
            work->pad.field_4 = 1;
        }
    }

    if ( work->alert_level >= 2 )
    {
        s19a_800D3CE4( work );
    }
}

int s19a_800D50B0( Work *work )
{
    int      i;
    MAP     *map;
    HZD_PAT *pat;
    HZD_PTP *pt;

    map = GM_GetMap( work->start_map );
    pat = map->hzd->def->routes;
    pat += work->param.root;

    work->n_nodes = pat->n_points;
    if ( work->n_nodes <= 0 )
    {
        return -1;
    }

    pt = pat->points;
    for ( i = 0; i < work->n_nodes; i++ )
    {
        work->nodes[ i ].vx = pt->x;
        work->nodes[ i ].vy = pt->y;
        work->nodes[ i ].vz = pt->z;
        work->nodes[ i ].pad = pt->command;
        pt++;
    }

    work->start_pos = work->nodes[ 0 ];
    work->field_BE8 = HZD_GetAddress( map->hzd, &work->start_pos, -1 );
    return 0;
}

int s19a_800D51A4( Work *work )
{
    if ( (unsigned char)work->param.c_root != ZAKO14Command.field_20 )
    {
        fprintf( 1, s19a_aRootChange_800E01DC );
        work->param.c_root = ZAKO14Command.field_20;
        s19a_800D50B0( work );
        return 1;
    }

    return 0;
}

void s19a_800D5210( Work *work )
{
    switch ( work->think3 )
    {
    case 0:
        if ( s03d_800D3184( work ) )
        {
            work->pad.field_4 = 0;
            work->think2 = 0;
            work->think3 = 1;
            s19a_800D3BE4( work );
            work->count3 = 0;
        }
        break;
    case 1:
        if ( s10a_800CCC58( work ) )
        {
            if ( s19a_800D51A4( work ) )
            {
                s10a_800CC448( work );
                work->next_node = work->n_nodes - 1;
                s19a_800D3CCC( work );
                work->pad.field_4 = 1;
                return;
            }
            if ( s19a_800D4438( work ) )
            {
                work->think3 = 2;
            }
            else
            {
                s19a_800D3BE4( work );
                work->count3 = 0;
            }
        }
        break;
    case 2:
        if ( s19a_800D4530( work ) )
        {
            s19a_800D3BE4( work );
            work->think3 = 1;
            work->count3 = 0;
        }
        break;
    }

    if ( (unsigned char)work->modetime[ 6 ] & 0x4 )
    {
        s19a_800D3E9C( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x2 )
    {
        s19a_800D3F70( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        s19a_800D3EB4( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x10 )
    {
        s19a_800D3F88( work );
    }
    else if ( work->alert_level >= 3 )
    {
        s19a_800D65D4();
        s19a_800D3CE4( work );
    }
}

void s19a_800D53B8( Work *work )
{
}

void s19a_800D53C0( Work *work )
{
    switch ( work->think3 )
    {
    case 4:
        if ( s19a_800D479C( work ) )
        {
            work->think3 = 5;
            work->count3 = 0;
        }
        break;
    case 5:
        if ( s19a_800D480C( work ) )
        {
            if ( ZAKO14Command.alert_mode == 0 )
            {
                work->next_node--;
                s19a_800D3BE4( work );
                s19a_800D3CCC( work );
            }
            else
            {
                s19a_800D3DD8( work );
            }
        }
        break;
    }

    if ( work->alert_level >= 2 )
    {
        s19a_800D3CE4( work );
    }
}

void s19a_800D5484( Work *work )
{
    switch ( work->think3 )
    {
    case 5:
        if ( s19a_800D4728( work ) )
        {
            s10a_800CC480( work );
            work->think3 = 8;
            work->count3 = 0;
        }
        break;
    case 8:
        if ( s03d_800D3184( work ) )
        {
            work->think3 = 9;
            work->count3 = 0;
        }
        if ( s19a_800D49E8( &work->target_pos, &work->control.mov, 1500 ) )
        {
            work->think3 = 10;
            work->count3 = 0;
        }
        break;
    case 9:
        if ( s14e_800CD0FC( work, 1500 ) )
        {
            work->think3 = 10;
            work->count3 = 0;
        }
        break;
    case 10:
        if ( s19a_800D4A88( work ) )
        {
            work->next_node--;
            s19a_800D3BE4( work );
            s19a_800D3CCC( work );
        }
        break;
    }

    if ( work->alert_level >= 2 || ( *(int *)&work->modetime[ 4 ] & 0x120000 ) )
    {
        s19a_800D3CE4( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        switch ( GM_NoisePower )
        {
        case 100:
            s19a_800D3CE4( work );
            break;
        case 255:
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            break;
        default:
            s19a_800D3CE4( work );
            break;
        }
        work->count3 = 0;
    }
}

void s19a_800D5624( Work *work )
{
    switch ( work->think3 )
    {
    case 5:
        if ( s19a_800D4580( work ) )
        {
            work->think3 = 8;
            work->count3 = 0;
            work->modetime[ 0 ]++;
        }
        break;
    case 8:
        if ( s03d_800D3184( work ) )
        {
            work->think3 = 10;
            work->count3 = 0;
        }
        if ( (unsigned int)work->count3 >= 33 && ( (unsigned char)work->modetime[ 6 ] & 0x1 ) )
        {
            s10a_800CC4C8( work );
            work->think3 = 5;
            work->count3 = 0;
        }
        break;
    case 10:
        if ( s19a_800D4A3C( work ) )
        {
            work->next_node--;
            s19a_800D3BE4( work );
            s19a_800D3CCC( work );
        }
        break;
    case 7:
        if ( s19a_800D46B8( work ) )
        {
            work->think2 = 0;
            work->think3 = 1;
            work->count3 = 0;
        }
        break;
    }

    if ( work->alert_level >= 3 )
    {
        s19a_800D3CE4( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x2 )
    {
        s19a_800D3F70( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x10 )
    {
        s19a_800D3F88( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        if ( GM_NoisePower == 200 || GM_NoisePower == 255 )
        {
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            work->count3 = 0;
        }
    }
}

void s19a_800D57F4( Work *work )
{
    switch ( work->think3 )
    {
    case 5:
        if ( s19a_800D4854( work ) )
        {
            s19a_800D3C6C( work );
            work->think3 = 9;
            work->count3 = 0;
        }
        break;
    case 9:
        work->pad.press |= 0x4;
        if ( s14e_800CD0FC( work, 500 ) )
        {
            if ( s19a_800D4AF8( work ) )
            {
                s19a_800D3C6C( work );
                work->count3 = 0;
            }
            else
            {
                work->think3 = 10;
                CleanAsiato();
                work->count3 = 0;
            }
        }
        break;
    case 10:
        if ( s19a_800D4A3C( work ) )
        {
            if ( ZAKO14Command.alert_mode == 0 )
            {
                work->next_node--;
                s19a_800D3BE4( work );
                s19a_800D3CCC( work );
            }
            else
            {
                s19a_800D3DD8( work );
            }
        }
        break;
    }

    if ( work->alert_level >= 2 || ( (unsigned char)work->modetime[ 6 ] & 0x2 ) )
    {
        s19a_800D3CE4( work );
        work->pad.sound = 240;
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        if ( ZAKO14Command.alert_mode == 0 )
        {
            s19a_800D3EB4( work );
        }
        else if ( GM_NoisePower != 5 )
        {
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            work->count3 = 0;
        }
        CleanAsiato();
    }
}

void s19a_800D59B8( Work *work )
{
    switch ( work->think3 )
    {
    case 11:
        if ( s19a_800D48D0( work ) )
        {
            s19a_800D3CFC( work );
            if ( ZAKO14Command.alert_mode != 0 )
            {
                work->pad.sound = 246;
            }
            else
            {
                work->pad.sound = 240;
            }
            work->alert_level = 255;
        }
        break;
    case 12:
        if ( s19a_800D48E0( work ) )
        {
            work->think1 = 1;
            work->think2 = 10;
            work->think3 = 23;
            work->pad.field_4 = 1;
            work->pad.sound = 240;
            work->count3 = 0;
            work->alert_level = 255;
        }
        break;
    case 13:
        if ( s19a_800D48E0( work ) )
        {
            s19a_800D3CFC( work );
            work->pad.sound = 240;
            work->alert_level = 255;
        }
        break;
    }
}

void s19a_800D5AB0( Work *work )
{
    int ret;

    switch ( work->think3 )
    {
    case 16:
        if ( s14e_800CD218( work ) )
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    case 17:
        if ( s19a_800D4C7C( work ) )
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    case 19:
        if ( s19a_800D4CD8( work ) )
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    case 20:
        if ( s19a_800D4D3C( work ) )
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    case 21:
        if ( s14e_800CD4A8( work ) )
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    case 22:
        ret = s19a_800D4E04( work );
        if ( ret != 0 )
        {
            work->think3 = ret;
            work->count3 = 0;
        }
        break;
    }

    if ( ( ZAKO14Command.time / 4 ) % 4 == work->param.index )
    {
        if ( (unsigned char)work->param.next == 255 )
        {
            if ( work->current_addr != ZAKO14_PlayerAddress )
            {
                if ( work->chase_dis <= 4000 )
                {
                    if ( work->chase_dis < work->sn_dis )
                    {
                        s19a_800D3CFC( work );
                    }
                    else if ( work->vision.pad == 2 )
                    {
                        goto found;
                    }
                    else
                    {
                        s19a_800D3CFC( work );
                    }
                }
                else
                {
                    if ( work->chase_dis < work->sn_dis )
                    {
                        s19a_800D3CFC( work );
                    }
                }
            }
        }
        else
        {
            if ( work->vision.pad == 2 )
            {
                goto found;
            }
            if ( !HZD_InsideZone( work->control.map->hzd, &work->control.mov, (unsigned char)work->param.next ) )
            {
                s19a_800D3CFC( work );
            }
        }
    }

    if ( work->vision.pad == 2 )
    {
    found:
        s19a_800D65D4();
        work->alert_level = 255;
    }
}

void s19a_800D5CB4( Work *work )
{
    int ret;

    switch ( work->think3 )
    {
    case 14:
        s10a_800CC480( work );
        if ( s03d_800D3184( work ) )
        {
            work->think3 = 15;
            work->count3 = 0;
        }
        break;
    case 15:
        ret = s14e_800CD184( work );
        if ( ret < 0 )
        {
            work->think3 = 14;
            work->count3 = 0;
        }
        else if ( ret > 0 )
        {
            work->think2 = 9;
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    }

    if ( work->sn_dis < work->chase_dis )
    {
        if ( work->chase_dis < 7000 && work->vision.pad != 2 )
        {
            goto end;
        }
        work->think2 = 9;
        work->think3 = 22;
        work->count3 = 0;
    }

    if ( work->vision.pad == 2 )
    {
        work->alert_level = 255;
    }

end:
    s19a_800D65D4();
}

void s19a_800D5DAC( Work *work )
{
    if ( work->think3 == 23 && s03d_800D3184( work ) )
    {
        work->think2 = 9;
        work->think3 = 22;
        work->count3 = 0;
    }

    if ( (unsigned char)work->param.next == 255 && ( (unsigned char)work->modetime[ 6 ] & 0x1 ) )
    {
        s19a_800D65D4();
        work->think2 = 7;
        work->think3 = 13;
        work->count3 = 0;
    }
    else if ( work->vision.pad == 2 )
    {
        work->think2 = 9;
        work->think3 = 22;
        work->count3 = 0;
    }
}

void s19a_800D5E58( Work *work )
{
    if ( s03d_800D3184( work ) )
    {
        work->think2 = 13;
        work->think3 = 24;
        work->think4 = 2;
        work->pad.field_4 = 0;
        work->count3 = 0;
    }

    if ( work->alert_level >= 2 || ( (unsigned char)work->modetime[ 6 ] & 0x2 ) )
    {
        s19a_800D3CE4( work );
    }

    if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        if ( GM_NoisePower != 5 )
        {
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            work->count3 = 0;
        }
    }

    if ( (unsigned char)work->modetime[ 6 ] & 0x10 )
    {
        s19a_800D3F88( work );
        work->pad.field_4 = 0;
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x4 )
    {
        s19a_800D3E9C( work );
        work->pad.field_4 = 0;
    }
}

void s19a_800D5F50( Work *work )
{
    s10a_800CC480( work );
    if ( s03d_800D3184( work ) || work->sn_dis < work->chase_dis || GM_AlertLevel == 100 )
    {
        work->think2 = 13;
        work->think3 = 24;
        work->think4 = 2;
        work->pad.field_4 = 0;
        work->count3 = 0;
    }

    if ( work->alert_level >= 2 || ( (unsigned char)work->modetime[ 6 ] & 0x2 ) )
    {
        s19a_800D3CE4( work );
    }

    if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        if ( GM_NoisePower != 5 )
        {
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            work->count3 = 0;
        }
    }

    if ( (unsigned char)work->modetime[ 6 ] & 0x10 )
    {
        s19a_800D3F88( work );
        work->pad.field_4 = 0;
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x4 )
    {
        s19a_800D3E9C( work );
        work->pad.field_4 = 0;
    }
}

void s19a_800D607C( Work *work )
{
    switch ( work->think3 )
    {
    case 24:
        s19a_800D4F38( work );
        break;
    case 25:
        s19a_800D40CC( work );
        break;
    case 26:
        s19a_800D4FB4( work );
        break;
    }

    if ( work->alert_level >= 2 || ( (unsigned char)work->modetime[ 6 ] & 0x2 ) )
    {
        s19a_800D3CE4( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        if ( GM_NoisePower != 5 )
        {
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            work->count3 = 0;
        }
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x10 )
    {
        s19a_800D3F88( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x4 )
    {
        s19a_800D3E9C( work );
    }
}

void s19a_800D61A4( Work *work )
{
    switch ( work->think2 )
    {
    case 6:
        s19a_800D5030( work );
        break;
    case 0:
        s19a_800D5210( work );
        break;
    case 1:
        work->control.radar_atr |= 0x1000;
        s19a_800D5624( work );
        break;
    case 2:
        work->control.radar_atr |= 0x1000;
        s19a_800D5484( work );
        break;
    case 3:
        work->control.radar_atr |= 0x1000;
        s19a_800D53B8( work );
        break;
    case 4:
        work->control.radar_atr |= 0x1000;
        s19a_800D53C0( work );
        break;
    case 5:
        work->control.radar_atr |= 0x1000;
        s19a_800D57F4( work );
        break;
    case 7:
        work->control.radar_atr |= 0x1000;
        s19a_800D59B8( work );
        break;
    }

    if ( ZAKO14Command.alert_mode != 0 )
    {
        s19a_800D3D6C( work );
    }
}

void s19a_800D62D0( Work *work )
{
    switch ( work->think2 )
    {
    case 8:
        s19a_800D5CB4( work );
        break;
    case 9:
        s19a_800D5AB0( work );
        break;
    case 10:
        s19a_800D5DAC( work );
        break;
    case 7:
        s19a_800D59B8( work );
        break;
    }

    if ( ZAKO14Command.alert_mode != 1 )
    {
        s19a_800D3DD8( work );
    }
}

void s19a_800D6388( Work *work )
{
    switch ( work->think2 )
    {
    case 11:
        s19a_800D5E58( work );
        break;
    case 12:
        s19a_800D5F50( work );
        break;
    case 13:
        s19a_800D607C( work );
        break;
    case 5:
        s19a_800D57F4( work );
        break;
    case 4:
        s19a_800D53C0( work );
        break;
    case 7:
        s19a_800D59B8( work );
        break;
    }

    if ( ZAKO14Command.alert_mode == 1 )
    {
        s19a_800D3D6C( work );
    }

    if ( ZAKO14Command.alert_mode == 0 )
    {
        ZAKO14Command.field_10C |= 1;
        work->think1 = 0;
        work->think2 = 6;
        work->think3 = 3;
        work->count3 = 0;
    }
}

void Zako11EThink_800D99B8( Work *work )
{
    work->pad.dir = -1;
    work->pad.press = 0;

    switch ( work->think1 )
    {
    case 0:
        work->act.field_1E = 1;
        s19a_800D61A4( work );
        break;
    case 1:
        work->act.field_1E = 1;
        s19a_800D62D0( work );
        break;
    case 2:
        work->act.field_1E = 0;
        s19a_800D6388( work );
        break;
    }

    if ( ZAKO14_GameFlag > 0 )
    {
        work->alert_level = 255;
    }
    else
    {
        work->alert_level = 0;
        work->control.radar_atr = 0;
    }
}

int s19a_800D6558( Work *work )
{
    int i;

    for ( i = 0; i < 8; i++ )
    {
        if ( ZAKO14Command.watchers[ i ].work == NULL )
        {
            ZAKO14Command.watchers[ i ].work = work;
            ZAKO14Command.watchers[ i ].field_4 = 2;
            return i;
        }
    }

    return -1;
}

void s19a_800D659C( int id )
{
    ZAKO14Command.watchers[ id ].work = NULL;
    ZAKO14Command.watchers[ id ].field_4 = 1;
}

void s19a_800D65BC( int alert )
{
    ZAKO14TOPCOMMAND.alert = alert;
}

void s19a_800D65C8( int mode )
{
    ZAKO14TOPCOMMAND.mode = mode;
}

void s19a_800D65D4( void )
{
    ZAKO14Command.target_addr = ZAKO14_PlayerAddress;
    ZAKO14Command.target_pos = ZAKO14_PlayerPosition;
    ZAKO14Command.target_map = ZAKO14_PlayerMap;
}

void s19a_800D6620( void )
{
    ZAKO14Command.target_addr = HZD_GetAddress( GM_WhereList[ 0 ]->map->hzd, &GM_NoisePosition, -1 );
    ZAKO14Command.target_pos = GM_NoisePosition;
    ZAKO14Command.target_map = GM_PlayerMap;
}

int s19a_800D6698( int map, int id )
{
    JDATA *list;
    int    i;

    list = &ZAKO14Command.jdata;
    if ( list->map == map )
    {
        for ( i = 0; i < list->count; i++ )
        {
            if ( list->data[ i ][ 0 ] == id )
            {
                return list->data[ i ][ 1 ];
            }
        }

        goto not_found;
    }

    return 0;

not_found:
    return -1;
}

int s19a_800D670C( char *opt, JDATA *list )
{
    int count;

    count = 0;
    do
    {
        list->data[ count ][ 0 ] = GCL_StrToInt( GCL_NextStr() );
        list->data[ count ][ 1 ] = GCL_StrToInt( GCL_NextStr() );
        count++;
    } while ( GCL_NextStr() != NULL );

    return count;
}

int s19a_800D676C( char *opt, short *zones )
{
    int   count;
    char *str;

    count = 0;
    while ( ( str = GCL_NextStr() ) != NULL )
    {
        *zones = GCL_StrToInt( str );
        zones++;
        count++;
    }

    return count;
}
