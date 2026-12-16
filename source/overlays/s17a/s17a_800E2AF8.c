#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "game/map.h"
#include "game/target.h"
#include "anime/animconv/anime.h"

SVECTOR s17a_800C5420 = { -854, 0, 0 };
SVECTOR s17a_800C5428 = { 0, -500, 1800 };

void s17a_800E2AF8( MATRIX *root, MATRIX *out )
{
    MATRIX rot;

    DG_SetPos( root );
    DG_MovePos( &s17a_800C5428 );

    RotMatrix_gte( &s17a_800C5420, &rot );
    MulRotMatrix0( &rot, out );

    SetRotMatrix( out );
    ReadRotMatrix( out );
}
