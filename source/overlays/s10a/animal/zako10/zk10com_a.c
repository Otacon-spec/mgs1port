#include "common.h"
#include "libgcl/libgcl.h"
#include "game/game.h"
#include "mts/mts.h"
extern CONTROL *GM_WhereList[ 96 ];
#include "animal/zako14/zako.h"

extern void NewAsiato( void );

typedef struct _Zako10Commander {
    int       field_00;
    COMMANDER base;
} Zako10Commander;

extern Zako10Commander ZAKO14Command;
extern void            NewPadVibration( unsigned char *data, int mode );

SVECTOR ZAKO14_TARGET_SIZE = {300, 1500, 300};
SVECTOR ZAKO14_TARGET_FORCE = {0, 0, 0};
SVECTOR ZAKO14_ATTACK_SIZE = {800, 500, 800};
SVECTOR ZAKO14_ATTACK_FORCE = {100, 0, 0};
SVECTOR ZAKO14_TOUCH_SIZE = {300, 800, 300};
SVECTOR ZAKO14_TOUCH_FORCE = {0, 0, 0};
SVECTOR ZAKO14_NO_POINT = {30000, 30000, 30000};
int     ZAKO14_EYE_LENGTH = 4000;

int s10a_ChaseDis[] = {
    4000, 4000, 7000, 8000,
    8000, 8000, 8000, 8000,
};

unsigned char s10a_800C3670[] = {0x01, 0x0A, 0x00, 0x00};
unsigned char s10a_800C3674[] = {0xFF, 0x0A, 0x00, 0x00};

TOP     SECTION(".bss") ZAKO14TOPCOMMAND;
int     SECTION(".bss") s10a_800E4A98;
int     SECTION(".bss") s10a_800E4A9C;
int     SECTION(".bss") s10a_800E4AA0;
int     SECTION(".bss") s10a_800E4AA4;
SVECTOR SECTION(".bss") s10a_800E4AA8;

int s10a_800CEA54( char *opt );

int s10a_800CE154( Work *work )
{
    int i;

    for ( i = 0; i < 8; i++ )
    {
        if ( ZAKO14Command.base.watchers[ i ].work == NULL )
        {
            ZAKO14Command.base.watchers[ i ].work = work;
            ZAKO14Command.base.watchers[ i ].field_4 = 2;
            return i;
        }
    }

    return -1;
}

void ZAKO14ResetWorkID( int id )
{
    ZAKO14Command.base.watchers[ id ].work = NULL;
    ZAKO14Command.base.watchers[ id ].field_4 = 1;
}

void ZAKO14SetTopCommAL( int alert )
{
    ZAKO14TOPCOMMAND.alert = alert;
}

void ZAKO14SetTopCommMD( int mode )
{
    ZAKO14TOPCOMMAND.mode = mode;
}

void ZAKO14SetGopointLast( void )
{
    ZAKO14Command.base.target_addr = s10a_800E4AA0;
    ZAKO14Command.base.target_pos = s10a_800E4AA8;
    ZAKO14Command.base.target_map = s10a_800E4AA4;
}

void s10a_800CE21C( void )
{
    ZAKO14Command.base.target_addr = HZD_GetAddress( GM_WhereList[ 0 ]->map->hzd, &GM_NoisePosition, -1 );
    ZAKO14Command.base.target_pos = GM_NoisePosition;
    ZAKO14Command.base.target_map = GM_PlayerMap;
}

int ZAKO14FindRoute( int map, int id )
{
    JDATA *list;
    int    i;

    list = &ZAKO14Command.base.jdata;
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

int s10a_800CE308( char *opt, JDATA *list )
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

int s10a_800CE368( char *opt, short *zones )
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

void s10a_800CE3C0( void )
{
    SVECTOR  pos;
    int      max, index, i, len;
    HZD_ZON *zone;

    max = 0;
    index = 0;

    for ( i = 0; i < ZAKO14Command.base.n_zones; i++ )
    {
        zone = &ZAKO14Command.base.map->hzd->def->zones[ ZAKO14Command.base.zones[ i ] ];
        pos.vx = zone->x;
        pos.vy = GM_PlayerPosition.vy;
        pos.vz = zone->z;

        len = GV_DiffVec3( &pos, &GM_PlayerPosition );
        if ( len > max )
        {
            max = len;
            index = i;
        }
    }

    ZAKO14Command.base.far_zone = index;
}

void s10a_800CE4B0( Zako10Commander *com )
{
    int   dis[ 8 ];
    int   i, iter, next, tmp;
    Work *work;

    for ( i = 0; i < com->base.n_watchers; i++ )
    {
        work = com->base.watchers[ ZAKO14Command.base.prio[ i ] ].work;
        dis[ i ] = *(int *)( (char *)work + 0xC28 );
    }

    for ( iter = com->base.n_watchers - 1; iter >= 0; iter = next )
    {
        next = -1;
        for ( i = 1; i <= iter; i++ )
        {
            if ( dis[ i - 1 ] > dis[ i ] )
            {
                tmp = dis[ i - 1 ];
                dis[ i - 1 ] = dis[ i ];
                dis[ i ] = tmp;

                tmp = ZAKO14Command.base.prio[ i - 1 ];
                ZAKO14Command.base.prio[ i - 1 ] = ZAKO14Command.base.prio[ i ];
                ZAKO14Command.base.prio[ i ] = tmp;

                next = i - 1;
            }
        }
    }

    for ( i = 0; i < com->base.n_watchers; i++ )
    {
        work = com->base.watchers[ ZAKO14Command.base.prio[ i ] ].work;
        *(int *)( (char *)work + 0xBF8 ) = s10a_ChaseDis[ ZAKO14Command.base.prio[ i ] ];
    }
}

void s10a_800CE600( WATCHER *watcher, int index )
{
    switch ( watcher->field_8 )
    {
    case 0:
        if ( watcher->field_4 == 1 )
        {
            watcher->field_8 = 1;
            watcher->field_0 = 1;
            ZAKO14Command.base.field_60++;
        }
        break;
    case 1:
        if ( --watcher->field_0 <= 0 )
        {
            watcher->field_8 = 2;
            watcher->field_0 = 0;
        }
        break;
    case 2:
        switch ( ZAKO14Command.base.alert_mode )
        {
        case 0:
            if ( ZAKO14Command.base.field_10C & 0x1 )
            {
                s10a_800CE3C0();
                watcher->field_4 = 2;
                watcher->field_8 = 0;
            }
            break;
        case 1:
            {
                Work *work = watcher->work;
                if ( ZAKO14Command.base.field_60 < 255 && *( (unsigned char *)work + 0xB78 ) == 255 )
                {
                    s10a_800CE3C0();
                    watcher->field_4 = 2;
                    watcher->field_8 = 0;
                }
            }
            break;
        }
        break;
    }
}

int s10a_800CE72C( int a, int b )
{
    return ( a >= b ) ? a : b;
}

void s10a_800CE744( int alert, Zako10Commander *comm )
{
    if ( ( comm->base.alert_level - alert ) > 4 )
    {
        comm->base.alert_level -= 4;
    }
    else
    {
        comm->base.alert_level = alert;
    }

    if ( comm->base.alert_level < ZAKO14TOPCOMMAND.alert )
    {
        comm->base.alert_level = ZAKO14TOPCOMMAND.alert;
    }

    ZAKO14SetTopCommAL( 0 );
}

void s10a_800CE7A8( Zako10Commander *comm )
{
    int level;

    switch ( comm->base.alert_mode )
    {
    case 0:
        if ( comm->base.alert_level >= 255 )
        {
            comm->base.alert_mode = 1;
            comm->base.alert_level = 255;
            GM_SeSet2( 0, 63, 42 );
            ZAKO14Command.base.field_60 = 0;
        }
        break;
    case 1:
        if ( comm->base.alert_level <= 0 )
        {
            comm->base.alert_mode = 2;
            comm->base.alert_time = 300;
        }

        level = comm->base.alert_level;
        if ( level > 256 )
        {
            level = 256;
        }
        if ( level > GM_AlertMax )
        {
            GM_AlertMax = level;
        }
        break;
    case 2:
        if ( --comm->base.alert_time <= 0 )
        {
            comm->base.alert_mode = 0;
            comm->base.alert_time = 0;
        }

        if ( comm->base.alert_level >= 255 )
        {
            comm->base.alert_level = 255;
            comm->base.alert_mode = 1;
            ZAKO14Command.base.field_60 = 0;
        }

        level = comm->base.alert_time;
        if ( level > 256 )
        {
            level = 256;
        }
        if ( level > GM_AlertMax )
        {
            GM_AlertMax = level;
        }
        break;
    }

    ZAKO14TOPCOMMAND.mode = comm->base.alert_mode;
}

void s10a_800CE8DC( void )
{
}

int s10a_800CE8E4( void )
{
    return 0;
}

void s10a_800CE8EC( void *work )
{
    int alert, i;

    s10a_800CE8DC();
    s10a_800CE8E4();

    alert = 0;

    for ( i = 0; i < ZAKO14Command.base.n_watchers; i++ )
    {
        if ( ZAKO14Command.base.watchers[ i ].field_4 == 2 )
        {
            alert = s10a_800CE72C( alert, *(int *)( (char *)ZAKO14Command.base.watchers[ i ].work + 0xB94 ) );
        }
        else if ( ZAKO14Command.base.watchers[ i ].field_4 == 1 )
        {
            s10a_800CE600( &ZAKO14Command.base.watchers[ i ], i );
        }
    }

    s10a_800CE744( alert, &ZAKO14Command );
    s10a_800CE7A8( &ZAKO14Command );
    s10a_800CE4B0( &ZAKO14Command );

    ZAKO14Command.base.field_10C = 0;
}

void s10a_800CE9E0( void )
{
    int z1, z2;

    z1 = HZD_Zone1( GM_PlayerAddress );
    z2 = HZD_Zone2( GM_PlayerAddress );
    if ( z1 == z2 && z1 != 255 )
    {
        s10a_800E4AA0 = GM_PlayerAddress;
        s10a_800E4AA8 = GM_PlayerPosition;
        s10a_800E4AA4 = GM_PlayerMap;
    }
}

int s10a_800CEA54( char *opt )
{
    int count, proc;

    count = 0;
    while ( opt != NULL )
    {
        proc = GCL_StrToInt( opt );
        opt = GCL_NextStr();
        GCL_ExecProc( proc, NULL );
        count++;
    }

    return count;
}

int s10a_800CEAB8( void )
{
    GV_MSG *msg;

    if ( GV_ReceiveMessage( ZAKO14Command.field_00, &msg ) > 0 )
    {
        return msg->message[ 0 ];
    }
    return -1;
}

void s10a_800CEAF4( void )
{
    switch ( s10a_800E4A9C )
    {
    case 0:
        if ( s10a_800CEAB8() == 1 )
        {
            s10a_800E4A9C = 1;
            NewPadVibration( s10a_800C3670, 1 );
            NewPadVibration( s10a_800C3674, 2 );
            if ( GM_StreamStatus() == -1 )
            {
                GM_VoxStream( *(int *)( (char *)&ZAKO14Command + 0x11C ), 0x40000000 );
            }
            *(int *)( (char *)&ZAKO14Command + 0x14 ) = 0;
        }
        break;
    case 1:
        if ( *(int *)( (char *)&ZAKO14Command + 0x14 ) >= 31 )
        {
            if ( GM_StreamStatus() == 1 )
            {
                GM_StreamPlayStart();
            }
        }
        break;
    case 2:
        break;
    }

    {
        int *p = (int *)&ZAKO14Command;
        p[ 5 ]++;
    }
}

void s10a_800CEBF0( void *work )
{
    s10a_800CEAF4();
    s10a_800CE9E0();
    s10a_800CE8EC( work );
    ZAKO14Command.base.time++;
}

void s10a_800CEC3C( void *work )
{
}

void s10a_800CEC44( SVECTOR *pos )
{
    *(SVECTOR *)( (char *)&ZAKO14Command - 8 ) = *pos;
    GM_Camera.interp_mode = 2;
    GM_Camera.interp = 4;
}

void s10a_800CEC88( void *work, int name, int where )
{
    int   i;
    char *opt;

    s10a_800E4A9C = 0;

    ZAKO14Command.base.field_20 = 0;
    ZAKO14Command.base.alert_level = 0;
    ZAKO14Command.field_00 = name;

    for ( i = 0; i < 8; i++ )
    {
        ZAKO14Command.base.watchers[ i ].field_0 = 0;
        ZAKO14Command.base.watchers[ i ].field_4 = 0;
        ZAKO14Command.base.watchers[ i ].field_8 = 0;
        ZAKO14Command.base.watchers[ i ].work = NULL;
    }

    for ( i = 7; i >= 0; i-- )
    {
        ZAKO14Command.base.prio[ i ] = i;
    }

    ZAKO14Command.base.time = 0;
    ZAKO14Command.base.alert_mode = 0;

    ZAKO14TOPCOMMAND.mode = 0;
    ZAKO14TOPCOMMAND.alert = 0;

    ZAKO14Command.base.map = GM_GetMap( where );

    opt = GCL_GetOption( 'v' );
    if ( opt )
    {
        ZAKO14Command.base.n_zones = s10a_800CE368( opt, ZAKO14Command.base.zones );
    }
    else
    {
        ZAKO14Command.base.n_zones = 1;
        ZAKO14Command.base.zones[ 0 ] = 0;
    }

    for ( i = 0; i < ZAKO14Command.base.n_zones; i++ )
    {
        fprintf( 1, "zone=%d ", ZAKO14Command.base.zones[ i ] );
    }

    ZAKO14Command.base.far_zone = 0;

    /* the flag store is written in both arms: retail keeps a single
       shared store whose base is also materialised in the delay slot */
    opt = GCL_GetOption( 'f' );
    if ( opt )
    {
        GCL_StrToInt( opt );
        s10a_800E4A98 = 1;
    }
    else
    {
        s10a_800E4A98 = 1;
    }

    NewAsiato();

    opt = GCL_GetOption( 'j' );
    if ( opt )
    {
        ZAKO14Command.base.jdata.count = s10a_800CE308( opt, &ZAKO14Command.base.jdata );
    }
    else
    {
        ZAKO14Command.base.jdata.count = 1;
        ZAKO14Command.base.jdata.data[ 0 ][ 0 ] = 0;
        ZAKO14Command.base.jdata.data[ 0 ][ 1 ] = 0;
    }

    ZAKO14Command.base.jdata.map = where;

    /* end_proc sits one word past the shared COMMANDER layout in this
       stage's revision (cf. s10a_800CEAF4) */
    opt = GCL_GetOption( 'b' );
    if ( opt )
    {
        *(int *)( (char *)&ZAKO14Command + 0x11C ) = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        *(int *)( (char *)&ZAKO14Command + 0x11C ) = 0;
    }

    ZAKO14Command.base.n_watchers = 0;
    opt = GCL_GetOption( 'n' );
    if ( opt ) ZAKO14Command.base.n_watchers = s10a_800CEA54( opt );

    ZAKO14Command.base.field_0 = 0;
    opt = GCL_GetOption( 'c' );
    if ( opt ) ZAKO14Command.base.field_0 = s10a_800CEA54( opt );

    ZAKO14Command.base.field_4 = 0;
    opt = GCL_GetOption( 's' );
    if ( opt ) ZAKO14Command.base.field_4 = s10a_800CEA54( opt );

    ZAKO14Command.base.field_110 = 0;
}
