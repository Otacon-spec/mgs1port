#include "common.h"
#include "libgv/libgv.h"

extern void s10a_800CEBF0( void *work );
extern void s10a_800CEC3C( void *work );
extern void s10a_800CEC88( void *work, int name, int where );

void *NewZako10Com( int name, int where, int argc, char **argv )
{
    void *work;

    work = GV_NewActor( 4, 0x24 );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, s10a_800CEBF0, s10a_800CEC3C, "zk10com.c" );
        s10a_800CEC88( work, name, where );
    }
    return work;
}
