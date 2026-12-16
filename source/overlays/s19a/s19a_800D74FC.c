/* zk19com.c: zako19 commander resource setup and actor factory. */

#include "common.h"
#include "game/game.h"
#include "libgcl/libgcl.h"
#include "../s10a/animal/zako10/zako10.h"

extern int fprintf( int, const char *, ... );

extern COMMANDER ZAKO14Command;
extern TOP       ZAKO14TOPCOMMAND;
extern int       ZAKO14_Unknown;
extern int       ZAKO14_GameFlag;

extern void s19a_800D7470( CommanderWork *work );
extern void s19a_800D74B0( CommanderWork *work );

/* InitWatchers has external linkage in s19a_800D68B4.c; only the
   zako19 commander TU calls it. */
extern int  InitWatchers( char *opt );
extern int  s19a_800D670C( char *opt, JDATA *list );
extern int  s19a_800D676C( char *opt, short *zones );
/* retail calls it with no arguments (cf. zk10com_a.c) */
extern void NewAsiato( void );

static void GetResources( CommanderWork *work, int name, int where )
{
    int i;
    char *opt;

    ZAKO14_GameFlag = 0;
    ZAKO14Command.field_20 = 0;
    ZAKO14Command.alert_level = 0;
    ZAKO14Command.field_0 = name;

    for ( i = 0; i < 8; i++ )
    {
        ZAKO14Command.watchers[ i ].field_0 = 0;
        ZAKO14Command.watchers[ i ].field_4 = 0;
        ZAKO14Command.watchers[ i ].field_8 = 0;
        ZAKO14Command.watchers[ i ].work = NULL;
    }

    for ( i = 7; i >= 0; i-- )
    {
        ZAKO14Command.prio[ i ] = i;
    }

    ZAKO14Command.time = 0;
    ZAKO14Command.alert_mode = 0;

    ZAKO14TOPCOMMAND.mode = 0;
    ZAKO14TOPCOMMAND.alert = 0;

    ZAKO14Command.map = GM_GetMap( where );

    opt = GCL_GetOption( 'v' );
    if ( opt )
    {
        ZAKO14Command.n_zones = s19a_800D676C( opt, ZAKO14Command.zones );
    }
    else
    {
        ZAKO14Command.n_zones = 1;
        ZAKO14Command.zones[ 0 ] = 0;
    }

    for ( i = 0; i < ZAKO14Command.n_zones; i++ )
    {
        fprintf( 1, "zone=%d ", ZAKO14Command.zones[ i ] );
    }

    ZAKO14Command.far_zone = 0;

    /* the flag store is written in both arms: retail keeps a single
       shared store whose base is also materialised in the delay slot */
    opt = GCL_GetOption( 'f' );
    if ( opt )
    {
        GCL_StrToInt( opt );
        ZAKO14_Unknown = 1;
    }
    else
    {
        ZAKO14_Unknown = 1;
    }

    NewAsiato();

    opt = GCL_GetOption( 'j' );
    if ( opt )
    {
        ZAKO14Command.jdata.count = s19a_800D670C( opt, &ZAKO14Command.jdata );
    }
    else
    {
        ZAKO14Command.jdata.count = 1;
        ZAKO14Command.jdata.data[ 0 ][ 0 ] = 0;
        ZAKO14Command.jdata.data[ 0 ][ 1 ] = 0;
    }

    ZAKO14Command.jdata.map = where;

    ZAKO14Command.n_watchers = 0;
    opt = GCL_GetOption( 'n' );
    if ( opt ) ZAKO14Command.n_watchers = InitWatchers( opt );

    ZAKO14Command.field_4 = 0;
    opt = GCL_GetOption( 'c' );
    if ( opt ) ZAKO14Command.field_4 = InitWatchers( opt );

    ZAKO14Command.field_8 = 0;
    opt = GCL_GetOption( 's' );
    if ( opt ) ZAKO14Command.field_8 = InitWatchers( opt );

    ZAKO14Command.field_110 = 0;
}

void *NewZako19Com( int name, int where )
{
    CommanderWork *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof(CommanderWork) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, s19a_800D7470, s19a_800D74B0, "zk19com.c" );
        GetResources( work, name, where );
    }
    return (void *)work;
}
