#include "enemy/eyeflash.h"
#include "game/game.h"
#include "animal/zako14/zako.h"

void s14e_800CA49C( Work *work, int arg1 );
extern TOP ZAKO14TOPCOMMAND;
extern COMMANDER ZAKO14Command;

int s14e_dword_800C34D8 = 0x00001676;
int s14e_dword_800C34DC = 0x0000FC18;
int s14e_dword_800C34E0 = 0x0000186A;
int s14e_dword_800C34E4 = 0x000001F4;
int s14e_dword_800C34E8 = 0x00001676;
int s14e_dword_800C34EC = 0x000007D0;
int s14e_dword_800C34F0 = 0x00000000;
int s14e_dword_800C34F4 = 0x00000000;
int s14e_dword_800C34F8 = 0x00000001;
int s14e_dword_800C34FC = 0x00000000;
int s14e_dword_800C3500 = 0x00000000;
int s14e_dword_800C3504 = 0x00000001;
int s14e_dword_800C3508 = 0x00000000;
int s14e_dword_800C350C = 0x00000000;
int s14e_dword_800C3510 = 0x00000001;
int s14e_dword_800C3514 = 0x00000000;
int s14e_dword_800C3518 = 0x00000000;
int s14e_dword_800C351C = 0x00000001;
int s14e_dword_800C3520 = 0x00000000;
int s14e_dword_800C3524 = 0x00000000;
int s14e_dword_800C3528 = 0x00000000;
int s14e_dword_800C352C = 0x00000000;
int s14e_dword_800C3530 = 0x00000000;
int s14e_dword_800C3534 = 0x00000000;
int s14e_dword_800C3538 = 0x00000001;
int s14e_dword_800C353C = 0x00000000;
int s14e_dword_800C3540 = 0x00000001;
int s14e_dword_800C3544 = 0x00000002;
int s14e_dword_800C3548 = 0x00000000;
int s14e_dword_800C354C = 0x00000001;
int s14e_dword_800C3550 = 0x00000002;
int s14e_dword_800C3554 = 0x00000000;
int s14e_dword_800C3558 = 0x00000000;
int s14e_dword_800C355C = 0x00000001;
int s14e_dword_800C3560 = 0x00000000;
int s14e_dword_800C3564 = 0x00000000;
int s14e_dword_800C3568 = 0x00000000;
int s14e_dword_800C356C = 0x00000000;
int s14e_dword_800C3570 = 0x00000000;
int s14e_dword_800C3574 = 0x00000001;
int s14e_dword_800C3578 = 0x00000002;
int s14e_dword_800C357C = 0x00000000;
int s14e_dword_800C3580 = 0x00000000;
int s14e_dword_800C3584 = 0x00000001;
int s14e_dword_800C3588 = 0x00000000;
int s14e_dword_800C358C = 0x00000000;
int s14e_dword_800C3590 = 0x00000001;
int s14e_dword_800C3594 = 0x00000000;
int s14e_dword_800C3598 = 0x00000001;
int s14e_dword_800C359C = 0x00000002;
int s14e_dword_800C35A0 = 0x00000000;
int s14e_dword_800C35A4 = 0x00000000;
int s14e_dword_800C35A8 = 0x00000000;
int s14e_dword_800C35AC = 0x00000000;
int s14e_dword_800C35B0 = 0x00000000;
int s14e_dword_800C35B4 = 0x00000000;
int s14e_dword_800C35B8 = 0x00000000;
int s14e_dword_800C35BC = 0x00000000;
int s14e_dword_800C35C0 = 0x00000000;
int s14e_dword_800C35C4 = 0x00000000;
int s14e_dword_800C35C8 = 0x00000000;
int s14e_dword_800C35CC = 0x00000000;
int s14e_dword_800C35D0 = 0x00000000;
int s14e_dword_800C35D4 = 0x00000000;
int s14e_dword_800C35D8 = 0x00000000;
int s14e_dword_800C35DC = 0x00000000;
int s14e_dword_800C35E0 = 0x00000000;
int s14e_dword_800C35E4 = 0x00000000;
int s14e_dword_800C35E8 = 0x00000000;
int s14e_dword_800C35EC = 0x00000000;
int s14e_dword_800C35F0 = 0x00000000;
int s14e_dword_800C35F4 = 0x00000000;
int s14e_dword_800C35F8 = 0x00000003;
int s14e_dword_800C35FC = 0x00000003;
int s14e_dword_800C3600 = 0x00000003;
int s14e_dword_800C3604 = 0x00000002;
int s14e_dword_800C3608 = 0x00000002;
int s14e_dword_800C360C = 0x00000002;
int s14e_dword_800C3610 = 0x00000003;
int s14e_dword_800C3614 = 0x00000003;
int s14e_dword_800C3618 = 0x00000003;
int s14e_dword_800C361C = 0x00000000;
int s14e_dword_800C3620 = 0x00000000;
int s14e_dword_800C3624 = 0x00000000;
int s14e_dword_800C3628 = 0x00000000;
int s14e_dword_800C362C = 0x00000000;
int s14e_dword_800C3630 = 0x00000001;
int s14e_dword_800C3634 = 0x00000001;
int s14e_dword_800C3638 = 0x00000002;
int s14e_dword_800C363C = 0x00000002;
int s14e_dword_800C3640 = 0x00000020;
int s14e_dword_800C3644 = 0x00000020;
int s14e_dword_800C3648 = 0x00000003;
int s14e_dword_800C364C = 0x00000009;
int s14e_dword_800C3650 = 0x00000009;
int s14e_dword_800C3654 = 0x00000002;
int s14e_dword_800C3658 = 0x00000002;
int s14e_dword_800C365C = 0x00000001;
int s14e_dword_800C3660 = 0x00000000;
int s14e_dword_800C3664 = 0x00000000;
int s14e_dword_800C3668 = 0x00000000;
int s14e_dword_800C366C = 0x00000000;
int s14e_dword_800C3670 = 0x00000003;
int s14e_dword_800C3674 = 0x00000017;
int s14e_dword_800C3678 = 0x00000017;
int s14e_dword_800C367C = 0x00000000;
int s14e_dword_800C3680 = 0x00000000;
int s14e_dword_800C3684 = 0x00000001;
int s14e_dword_800C3688 = 0x00000001;
int s14e_dword_800C368C = 0x00000001;
int s14e_dword_800C3690 = 0x00000000;
int s14e_dword_800C3694 = 0x00000000;
int s14e_dword_800C3698 = 0x00000006;
int s14e_dword_800C369C = 0x00000006;
int s14e_dword_800C36A0 = 0x00000000;
int s14e_dword_800C36A4 = 0x00000000;
int s14e_dword_800C36A8 = 0x00000000;
int s14e_dword_800C36AC = 0x00000000;
int s14e_dword_800C36B0 = 0x00000002;
int s14e_dword_800C36B4 = 0x00000002;
int s14e_dword_800C36B8 = 0x00000002;
int s14e_dword_800C36BC = 0x00000002;
int s14e_dword_800C36C0 = 0x00000000;
int s14e_dword_800C36C4 = 0x00000000;
int s14e_dword_800C36C8 = 0x00000000;
int s14e_dword_800C36CC = 0x00000000;
int s14e_dword_800C36D0 = 0x00000000;
int s14e_dword_800C36D4 = 0x00000000;
int s14e_dword_800C36D8 = 0x00000000;
int s14e_dword_800C36DC = 0x00000000;
int s14e_dword_800C36E0 = 0x00000000;
int s14e_dword_800C36E4 = 0x00000000;
int s14e_dword_800C36E8 = 0x00000000;
int s14e_dword_800C36EC = 0x00000000;

const char s14e_dword_800DCF30[] = "kirari01";
const char s14e_dword_800DCF3C[] = {0x0, 0x0, 0x0, 0x0};

void s14e_800CCB60( Work *work )
{
    work->target_addr = ZAKO14_PlayerAddress;
    work->target_pos = ZAKO14_PlayerPosition;
    work->target_map = ZAKO14_PlayerMap;
}
void s14e_800CCBA8( Work *work )
{
    HZD_ZON *zone;

    zone = HZD_GetZone( work->control.map->hzd, work->param.next );
    work->target_addr = work->param.next | ( work->param.next << 8 );
    work->target_pos.vx = zone->x;
    work->target_pos.vy = zone->y;
    work->target_pos.vz = zone->z;
    work->target_map = work->start_map;
}
void s14e_800CCC04( Work *work )
{
    if ( work->param.next == 255 )
    {
        work->think2 = 1;
        work->think1 = 0;
        work->think3 = 4;
    }
    else
    {
        work->think2 = 3;
        work->think1 = 0;
        work->think3 = 16;
        s14e_800CCBA8( work );
    }

    work->count3 = 0;
    work->pad.field_4 = 1;
}
void s14e_800CCC04( Work *work );
void s14e_800CCC70( Work *work )
{
    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;
    work->count3 = 0;
    work->pad.field_4 = 1;
}
int s14e_800CCC8C( SVECTOR *from, SVECTOR *to )
{
    SVECTOR diff;

    GV_SubVec3( to, from, &diff );
    diff.vy = 0;

    return GV_VecDir2( &diff );
}
int s14e_800CCCC4( Work *work )
{
    SVECTOR  diff;
    HZD_HDL *hzd;
    SVECTOR *tpos;
    int      current, target;
    int      next, next2, next3;
    HZD_ZON *zone;
    CONTROL *control;
    int      reach;

    hzd = work->control.map->hzd;

    if ( work->target_map == work->control.map->index )
    {
        tpos = &work->target_pos;
        target = work->target_addr;
    }
    else
    {
        tpos = &work->target_pos;
        next = ZAKO14FindRoute( work->control.map->index, work->target_map );
        target = ( next << 8 ) | next;

        zone = &hzd->def->zones[ next ];
        tpos->vx = zone->x;
        tpos->vy = zone->y;
        tpos->vz = zone->z;
    }

    control = &work->control;

    current = work->current_addr = HZD_GetAddress( hzd, &control->mov, work->current_addr );
    reach = HZD_ReachTo( hzd, current, work->next_addr );
    if ( target != work->last_addr || reach <= 0 )
    {
        work->last_addr = target;

        if ( HZD_ReachTo( hzd, current, target ) < 2 )
        {
            if ( work->target_map == work->control.map->index )
            {
                work->next_pos = *tpos;
                work->next_addr = target;
                GV_SubVec3( &work->next_pos, &control->mov, &diff );
                work->pad.dir = GV_VecDir2( &diff );
                return -1;
            }

            next2 = ZAKO14FindRoute( work->target_map, control->map->index );
            control->map = GM_GetMap( work->target_map );

            zone = &control->map->hzd->def->zones[ next2 ];
            control->mov.vx = zone->x;
            control->mov.vy = zone->y;
            control->mov.vz = zone->z;

            work->current_addr = -1;
            work->last_addr = -1;

            return control->rot.vy;
        }

        next3 = HZD_Navigate( hzd, current, target, &control->mov );
        zone = &hzd->def->zones[ next3 ];

        if ( work->chase_dis == 4000 )
        {
            work->next_pos.vx = zone->x + 250;
            work->next_pos.vy = zone->y;
            work->next_pos.vz = zone->z + 250;
        }
        else
        {
            work->next_pos.vx = zone->x;
            work->next_pos.vy = zone->y;
            work->next_pos.vz = zone->z;
        }

        work->next_pos.vx = zone->x;
        work->next_pos.vy = zone->y;
        work->next_pos.vz = zone->z;

        work->next_addr = ( next3 & 0xFF ) | ( ( next3 & 0xFF ) << 8 );
    }

    GV_SubVec3( &work->next_pos, &work->control.mov, &diff );

    tpos = &diff;
    return GV_VecDir2( tpos );
}

int s14e_800CCF84( Work *work )
{
    if ( work->count3 == 0 )
    {
        s14e_800CA49C( work, 0 );
        GM_SeSet( &work->control.mov, 83 );
        NewEyeflash( &work->body.objs->objs[ 6 ].world, &work->control.mov, (char *)s14e_dword_800DCF30, 0 );
    }

    if ( work->count3 >= 0 && work->count3 <= 19 )
    {
        work->pad.press |= 0x20;
        work->count3++;
        return 0;
    }

    return 1;
}
int s14e_800CD024( Work *work )
{
    if ( work->count3 == 0 )
    {
        GM_SeSet( &work->control.mov, 83 );
        s14e_800CA49C( work, 0 );
    }

    if ( work->count3 < 0 || work->count3 > 20 ) return 1;

    work->count3++;
    return 0;
}

int s14e_800CCCC4( Work *work );

int s14e_800CD08C( Work *work )
{
    if ( ( work->count3 & 0x1F ) == 0 )
    {
        work->current_addr = -1;
        work->last_addr = -1;
        s14e_800CCCC4( work );
    }

    work->pad.dir = s14e_800CCCC4( work );
    if ( work->pad.dir < 0 ) return 1;

    work->count3++;
    return 0;
}
int s14e_800CD0FC( Work *work, int r )
{
    SVECTOR diff;
    int     x, z;

    diff.vx = x = work->target_pos.vx - work->control.mov.vx;
    diff.vz = z = work->target_pos.vz - work->control.mov.vz;

    if ( x <= -r || x >= r || z <= -r || z >= r )
    {
        work->pad.dir = GV_VecDir2( &diff );
        work->count3++;
        return 0;
    }

    return 1;
}

int s14e_800CD184( Work *work )
{
    s14e_800CCB60( work );
    if ( work->control.map->index != work->target_map ) return -1;

    if ( work->count3 & 0x10 )
    {
        work->current_addr = HZD_GetAddress( work->control.map->hzd, &work->control.mov, -1 );
        if ( HZD_ReachTo( work->control.map->hzd, work->current_addr, work->target_addr ) >= 2 ) return -1;
    }

    return s14e_800CD0FC( work, 1500 );
}
int s14e_800CD218( Work *work )
{
    int count;

    work->pad.press |= 0x10000;
    work->pad.dir = work->sn_dir;
    count = work->count3;

    if ( count == 0 ) work->count3 = GV_RandU( 8 );
    if ( count <= 8 && ( count % 2 ) == 0 ) work->pad.press |= 0x40000;
    if ( count >= 12 ) return 1;

    work->count3++;
    return 0;
}

int s14e_800CD2B4( Work *work )
{
    work->pad.press |= 0x20000;
    if ( work->count3 == 0 ) work->pad.press |= 0x80000;
    if ( work->count3 < 0 || work->count3 > 80 ) return 1;

    switch ( work->param.next )
    {
    case 0:
        work->pad.dir = 1536;
        break;
    case 9:
        work->pad.dir = 2048;
        break;
    case 3:
        work->pad.dir = 2560;
        break;
    case 23:
        work->pad.dir = 3072;
        break;
    case 2:
        work->pad.dir = 3584;
        break;
    case 32:
        work->pad.dir = 0;
        break;
    case 1:
        work->pad.dir = 512;
        break;
    case 6:
        work->pad.dir = 1024;
        break;
    }

    work->count3++;
    return 0;
}

const char s14e_dword_800DCFC4[] = {0x0, 0x0, 0x0, 0x0};
int s14e_800CD37C( Work *work )
{
    work->pad.press |= 0x10000;

    if ( work->count3 == 30 )
    {
        goto arm;
    }
    if ( work->body.is_end )
    {
        return 1;
    }
    goto tail;
arm:
    work->pad.press |= 0x100000;
    work->field_C04 = ((SVECTOR *)&s14e_dword_800C34D8)[ work->param.index ];
tail:
    work->pad.dir = s14e_800CCC8C( &work->control.mov, &((SVECTOR *)&s14e_dword_800C34D8)[ work->param.index ] );
    work->count3++;
    return 0;
}
int s14e_800CD440( Work *work )
{
    work->pad.press |= 0x10000;
    if ( work->count3 == 0 )
    {
        work->pad.press |= 0x200000;
    }
    else
    {
        if ( work->field_8FC != 0 ) return 1;
        if ( work->count3 < 0 || work->count3 > 30 ) return 1;
    }

    work->pad.dir = work->sn_dir;
    work->count3++;
    return 0;
}

int s14e_800CD4A8( Work *work )
{
    int count;

    count = work->count3;
    work->pad.press |= 0x10000;
    work->pad.dir = work->sn_dir;

    if ( count < 10 ) goto parity;
    if ( count < 20 ) goto tail;
    return 1;
parity:
    if ( ( count & 1 ) == 0 )
    {
        work->pad.press |= 0x40000;
    }
tail:
    work->count3++;
    return 0;
}
int s14e_800CD514( Work *work )
{
    if ( work->count3 >= 201 )
        return 1;
    work->pad.press |= 0x10000;
    work->pad.dir = work->sn_dir;
    work->count3++;
    return 0;
}
int s14e_800CD55C( Work *work )
{
    if ( work->sn_dis < 800 )
    {
        work->pad.press |= 0x10000;
        return 1;
    }
    work->pad.dir = work->sn_dir;
    work->count3++;
    return 0;
}
int s14e_800CD5A4( Work *work )
{
    int *tab;
    int idx;
    int flag;

    work->pad.press |= 0x10000;
    work->pad.dir = work->sn_dir;

    if ( work->count3 == 16 )
    {
        work->count3 += GV_RandU( 14 );
    }

    if ( (unsigned)work->count3 < 33 ) goto tail;

    tab = &s14e_dword_800C34F0;
    flag = ZAKO14_GameFlag;
    switch ( *(int *)( work->param.index * 64 + flag * 4 + (int)tab ) )
    {
    case 0:
        if ( work->sn_dis < 800 )
        {
            if ( !( GM_PlayerStatus & 0x1060 ) ) return 10;
            return 6;
        }
        return 6;
    case 2:
        return 7;
    case 3:
        return 12;
    case 4:
        return 13;
    case 1:
        return 14;
    }
tail:
    work->count3++;
    return 0;
}
const char s14e_dword_800DCFDC[] = {0x0, 0x0, 0x0, 0x0};
int s14e_800CD6C4( Work *work )
{
    char *table = (char *)&s14e_dword_800C35F0;

    work->pad.press |= 0x10000;
    work->pad.dir = work->sn_dir;
    work->param.next = table[ work->param.index * 64 + ZAKO14_GameFlag * 4 ];
    return 15;
}
void s14e_800CD714( Work *work )
{
    s14e_800CCC04( work );
}
void s14e_800CD734( Work *work )
{
    if ( work->think3 == 0 )
    {
        s14e_800CD714( work );
    }
}
void s14e_800CD764( Work *work )
{
    switch ( work->think3 )
    {
    case 1:
        if ( !s14e_800CCF84( work ) ) break;
        s14e_800CCC04( work );

        if ( ZAKO14Command.alert_mode != 0 )
        {
            work->pad.sound = 246;
        }
        else
        {
            work->pad.sound = 240;
        }
        work->alert_level = 255;
        break;
    case 2:
        if ( !s14e_800CD024( work ) ) break;
        work->think1 = 0;
        work->think2 = 3;
        work->think3 = 16;
        work->pad.field_4 = 1;
        work->count3 = 0;
        work->pad.sound = 240;
        work->alert_level = 255;
        break;
    case 3:
        if ( !s14e_800CD024( work ) ) break;
        s14e_800CCC04( work );
        work->pad.sound = 240;
        work->alert_level = 255;
        break;
    }
}

void s14e_800CD858( Work *work )
{
    int res;

    switch ( (short)( work->think3 - 6 ) )
    {
    case 0:
        if ( s14e_800CD218( work ) )
        {
            work->think3 = 14;
            work->count3 = 0;
        }
        break;
    case 1:
        if ( s14e_800CD2B4( work ) )
        {
            work->think3 = 14;
            work->count3 = 0;
        }
        break;
    case 3:
        if ( s14e_800CD37C( work ) )
        {
            s14e_800CCC70( work );
            work->count3 = 0;
        }
        break;
    case 4:
        if ( s14e_800CD440( work ) )
        {
            work->think3 = 14;
            work->count3 = 0;
        }
        break;
    case 5:
        if ( s14e_800CD4A8( work ) )
        {
            work->think3 = 14;
            work->count3 = 0;
        }
        break;
    case 6:
        if ( s14e_800CD514( work ) )
        {
            work->think3 = 14;
            work->count3 = 0;
        }
        break;
    case 7:
        if ( s14e_800CD55C( work ) )
        {
            work->think3 = 10;
            work->count3 = 0;
        }
        break;
    case 9:
        res = s14e_800CD5A4( work );
        if ( res )
        {
            work->think3 = res;
            work->count3 = 0;
        }
        break;
    case 8:
        res = s14e_800CD6C4( work );
        if ( res )
        {
            work->think3 = res;
            work->count3 = 0;
        }
        if ( HZD_InsideZone( work->control.map->hzd, &work->control.mov, work->param.next ) == 0 )
        {
            s14e_800CCC04( work );
        }
        break;
    }

    if ( work->vision.pad == 2 )
    {
        ZAKO14SetGopointLast();
        work->alert_level = 255;
    }
}
void s14e_800CD9DC( Work *work )
{
    int res;

    switch ( work->think3 )
    {
    case 4:
        s14e_800CCB60( work );
        res = s14e_800CD08C( work );
        if ( res )
        {
            work->think3 = 5;
            work->count3 = 0;
        }
        break;
    case 5:
        res = s14e_800CD184( work );
        if ( res < 0 )
        {
            work->think3 = 4;
            work->count3 = 0;
        }
        else if ( res > 0 )
        {
            work->think2 = 2;
            work->think3 = 14;
            work->count3 = 0;
        }
        break;
    }

    if ( work->sn_dis < 800 && GM_PlayerStance == STAND )
    {
        work->think2 = 2;
        work->think3 = 10;
        work->count3 = 0;
        work->pad.press |= 0x10000;
        work->pad.dir = work->sn_dir;
    }

    if ( work->vision.pad == 2 )
    {
        work->alert_level = 255;
    }
    ZAKO14SetGopointLast();
}

void s14e_800CDADC( Work *work )
{
    if ( work->think3 == 16 )
    {
        if ( s14e_800CD08C( work ) )
        {
            work->think2 = 2;
            work->think3 = 14;
            work->count3 = 0;
        }
    }

    if ( work->sn_dis < 800 && GM_PlayerStance == STAND )
    {
        work->think2 = 2;
        work->think3 = 10;
        work->count3 = 0;
        work->pad.press |= 0x10000;
        work->pad.dir = work->sn_dir;
    }
}
void s14e_800CDB78( Work *work )
{
    switch ( work->think2 )
    {
    case 0:
        s14e_800CD734( work );
        break;
    case 1:
        s14e_800CD9DC( work );
        break;
    case 2:
        s14e_800CD858( work );
        break;
    case 3:
        s14e_800CDADC( work );
        break;
    case 4:
        s14e_800CD764( work );
        break;
    }
}

void s14e_800CDC08( Work *work )
{
    work->pad.dir = -1;
    work->control.radar_atr = 5;
    work->pad.press = 0;
    work->alert_level = 0xFF;
    if ( work->think1 == 0 )
    {
        work->act.field_1E = 1;
        s14e_800CDB78( work );
    }
}
