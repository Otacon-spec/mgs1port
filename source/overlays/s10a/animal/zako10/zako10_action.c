#include "common.h"
#include "zako10.h"

/*
 * The retail object this file stands for reserved eight bytes of .bss right
 * before ZAKO14Command.  Retail exports no symbol for them and no zako10 code
 * refers to them, but the reservation drives the .bss layout of every object
 * linked after it (s10a_800E4968..s10a_800E4B38).
 */
int SECTION(".bss") s10a_bss_800E4968_pad[ 2 ];

/*
 * Action callbacks selected by s10a_800CA43C() for the dummied-out zako10
 * debug controls. Retail keeps every one of them empty (a bare "jr ra").
 */
void s10a_800CAF50( Work *work, int time )
{
}

void s10a_800CAF58( Work *work, int time )
{
}

void s10a_800CAF60( Work *work, int time )
{
}

void s10a_800CAF68( Work *work, int time )
{
}

void s10a_800CAF70( Work *work, int time )
{
}

void s10a_800CAF78( Work *work, int time )
{
}

void s10a_800CAF80( Work *work, int time )
{
}

void s10a_800CAF88( Work *work, int time )
{
}

void s10a_800CAF90( Work *work, int time )
{
}

void s10a_800CAF98( Work *work, int time )
{
}

void s10a_800CAFA0( Work *work, int time )
{
}
