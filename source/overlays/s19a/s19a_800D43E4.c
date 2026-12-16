#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"

u_short s19a_dword_800C36C4[] = {100, 50, 25, 10};
u_short s19a_dword_800C36CC[] = {300, 15, 30, 60, 90, 0, 0, 30000};
int s19a_dword_800C36DC[] = {
    0x0000, 0x0001, 0x0002, 0x0004, 0x0004, 0x0040, 0x0080, 0x0200,
    0x0400, 0x0800, 0x0100, 0x10000, 0, 0, 0, 0,
    0x0000, 0x0001, 0x0002, 0x0004, 0x0004, 0x0040, 0x0080, 0x0200,
    0x0400, 0x0800, 0, 0, 0, 0, 0, 0,
};

extern int     s14e_800CD0FC( Work *work, int dist );

int s10a_800CCC58( Work *work )
{
    if ( work->pad.time != 0 )
    {
        work->pad.press |= work->pad.field_8;
        work->pad.time--;
    }
    return s14e_800CD0FC( work, 350 ) != 0;
}

int s19a_800D4438( Work *work )
{
    int con;
    int a0;
    int r;
    int command;
    int time, act;

    command = work->target_pos.pad;
    con = ( command & 0x1C00 ) >> 10;
    r = GV_RandU( 100 );
    a0 = con & 3;
    con = con & 4;

    if ( r >= s19a_dword_800C36C4[ a0 ] || *(short *)&work->padB4C[ 0 ] == 1 )
    {
        work->pad.time = 0;
        work->pad.field_8 = 0;
        *(short *)&work->padB4C[ 0 ] = 0;
        return 0;
    }

    if ( con != 0 )
    {
        *(short *)&work->padB4C[ 0 ] = 1;
    }

    time = ( command & 0xE0 ) >> 5;
    work->pad.time = s19a_dword_800C36CC[ time ];
    act = command & 0x1F;
    work->pad.field_8 = s19a_dword_800C36DC[ act ];

    if ( command & 0x10 )
    {
        return 0;
    }

    work->pad.dir = ( command & 0x300 ) << 2;
    return 1;
}

int s19a_800D4530( Work *work )
{
    if ( work->pad.time != 0 )
    {
        work->pad.press |= work->pad.field_8;
        work->pad.time--;
    }
    else if ( work->action2 == NULL )
    {
        return 1;
    }
    return 0;
}
