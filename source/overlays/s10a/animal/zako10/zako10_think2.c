#include "game/game.h"
#include "zako10.h"

extern int     s10a_800CCF6C( Work *work, int dist );
extern u_short s10a_word_800C3574[];
extern u_short s10a_word_800C357C[];
extern int     s10a_dword_800C358C[];

int s10a_800CCC58( Work *work )
{
    if ( work->pad.time != 0 )
    {
        work->pad.press |= work->pad.field_8;
        work->pad.time--;
    }
    return s10a_800CCF6C( work, 350 ) != 0;
}

int s10a_800CCCAC( Work *work )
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

    if ( r >= s10a_word_800C3574[ a0 ] || *(short *)&work->padB4C[ 0 ] == 1 )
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
    work->pad.time = s10a_word_800C357C[ time ];
    act = command & 0x1F;
    work->pad.field_8 = s10a_dword_800C358C[ act ];

    if ( command & 0x10 )
    {
        return 0;
    }

    work->pad.dir = ( command & 0x300 ) << 2;
    return 1;
}

int s10a_800CCDA4( Work *work )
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
