#include "common.h"
#include "sound/g_sound.h"
#include "game/game.h"
#include "game/camera.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"
#include "include/linkvar.h"
#include "../s10a/animal/zako10/zako10.h"

extern int       fprintf( int, const char *, ... );

/* zk19com.c data (zako14com.c layout) */
SVECTOR ZAKO14_TARGET_SIZE = {300, 1500, 300};
SVECTOR ZAKO14_TARGET_FORCE = {0, 0, 0};
SVECTOR ZAKO14_ATTACK_SIZE = {800, 500, 800};
SVECTOR ZAKO14_ATTACK_FORCE = {100, 0, 0};
SVECTOR ZAKO14_TOUCH_SIZE = {300, 800, 300};
SVECTOR ZAKO14_TOUCH_FORCE = {0, 0, 0};
SVECTOR ZAKO14_NO_POINT = {30000, 30000, 30000};
int     ZAKO14_EYE_LENGTH = 4000;

SVECTOR   SECTION(".bss") s19a_svec_800E0CC0;
COMMANDER SECTION(".bss") ZAKO14Command;
int       SECTION(".bss") s19a_dword_800E0DE4;   /* unreferenced, pads the command block to 0x120 */
TOP       SECTION(".bss") ZAKO14TOPCOMMAND;
int       SECTION(".bss") ZAKO14_Unknown;
int       SECTION(".bss") ZAKO14_GameFlag;
int       SECTION(".bss") ZAKO14_PlayerAddress;
int       SECTION(".bss") ZAKO14_PlayerMap;
SVECTOR   SECTION(".bss") ZAKO14_PlayerPosition;

int ChaseDis[ 8 ] = {
    3000, 4000, 7000, 8000,
    8000, 8000, 8000, 8000,
};

int SoundPlayTime = 0;

extern void CleanAsiato( void );
extern void s19a_800D65BC( int alert );
extern int  s19a_800D670C( char *opt, JDATA *list );
extern int  s19a_800D676C( char *opt, short *zones );
extern void s03d_800D42DC( void );

int s19a_800D68B4( int mod )
{
    return ZAKO14Command.time % mod;
}

static void s19a_800D68F4( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "dareda!!\n" );
        *id = SE_V_ENE_FOUND01;
        break;
    case 1:
        fprintf( 1, "dareda!!\n" );
        *id = SE_V_ENE_FOUND01;
        break;
    }
}

static void s19a_800D6948( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "nanno otoda!!\n" );
        *id = SE_V_ENE_NOISE;
        break;
    case 1:
        fprintf( 1, "nanno otoda!!\n" );
        *id = SE_V_ENE_NOISE;
        break;
    }
}

static void s19a_800D699C( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "tadano hakoka\n" );
        *id = SE_V_ENE_JUSTABOX;
        break;
    case 1:
        fprintf( 1, "tadano hakoka\n" );
        *id = SE_V_ENE_JUSTABOX;
        break;
    }
}

static void s19a_800D69F0( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "kono asiatoha??\n" );
        *id = SE_V_ENE_FOOTPRINTS;
        break;
    case 1:
        fprintf( 1, "kono asiatoha??\n" );
        *id = SE_V_ENE_FOOTPRINTS;
        break;
    }
}

static void s19a_800D6A44( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "kinoseika !!\n" );
        *id = SE_V_ENE_NOTHING;
        break;
    case 1:
        fprintf( 1, "kinoseika !!\n" );
        *id = SE_V_ENE_NOTHING;
        break;
    }
}

static void s19a_800D6A98( int *id )
{
    switch ( s19a_800D68B4( 3 ) )
    {
    case 0:
        fprintf( 1, "itazo \n" );
        *id = SE_V_ENE_FOUND03;
        break;
    case 1:
        fprintf( 1, "kottida!!\n" );
        *id = SE_V_ENE_FOUND02;
        break;
    case 2:
        fprintf( 1, "kottida!!\n" );
        *id = SE_V_ENE_FOUND02;
        break;
    }
}

static void s19a_800D6B28( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "haitini modoruzo!!\n" );
        *id = SE_V_ENE_RETURN;
        break;
    case 1:
        fprintf( 1, "haitini modoruzo!!\n" );
        *id = SE_V_ENE_RETURN;
        break;
    }
}

static void s19a_800D6B7C( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "kottida !!\n" );
        *id = SE_V_ENE_FOUND02;
        break;
    case 1:
        *id = SE_DUMMY;
        return;
    }
}

static int GetSoundId( int id )
{
    switch ( id )
    {
    case 240:
        s19a_800D68F4( &id );
        break;
    case 241:
        s19a_800D6948( &id );
        break;
    case 242:
        s19a_800D699C( &id );
        break;
    case 243:
        s19a_800D69F0( &id );
        break;
    case 244:
        s19a_800D6A44( &id );
        break;
    case 245:
        s19a_800D6B28( &id );
        break;
    case 246:
        s19a_800D6A98( &id );
        break;
    case 247:
        s19a_800D6B7C( &id );
        break;
    }

    return id;
}

static void ChangePrio( COMMANDER *com )
{
    int dis[ 8 ];
    int i, iter, next, tmp;
    Work *work;

    for ( i = 0; i < com->n_watchers; i++ )
    {
        work = com->watchers[ ZAKO14Command.prio[ i ] ].work;
        dis[ i ] = work->sn_dis;
    }

    for ( iter = com->n_watchers - 1; iter >= 0; iter = next )
    {
        next = -1;
        for ( i = 1; i <= iter; i++ )
        {
            if ( dis[ i - 1 ] > dis[ i ] )
            {
                tmp = dis[ i - 1 ];
                dis[ i - 1 ] = dis[ i ];
                dis[ i ] = tmp;

                tmp = ZAKO14Command.prio[ i - 1 ];
                ZAKO14Command.prio[ i - 1 ] = ZAKO14Command.prio[ i ];
                ZAKO14Command.prio[ i ] = tmp;

                next = i - 1;
            }
        }
    }

    for ( i = 0; i < com->n_watchers; i++ )
    {
        work = com->watchers[ ZAKO14Command.prio[ i ] ].work;
        work->chase_dis = ChaseDis[ ZAKO14Command.prio[ i ] ];
    }
}

void s19a_800D6DF4( COMMANDER *comm )
{
    int id, dist, i;
    Work *work;

    if ( --SoundPlayTime < 0 ) SoundPlayTime = 0;
    if ( SoundPlayTime > 0 ) return;

    id = 0;
    dist = 100000;

    for ( i = 0; i < comm->n_watchers; i++ )
    {
        if ( comm->watchers[ i ].field_4 == 2 )
        {
            work = comm->watchers[ i ].work;
            if ( work->pad.sound != 0 && work->sn_dis < dist )
            {
                id = work->pad.sound;
                dist = work->sn_dis;
            }
            work->pad.sound = 0;
        }
    }

    if ( id != 0 )
    {
        SoundPlayTime = 30;
        GM_SeSet2( 0, 48, GetSoundId( id ) );
    }
}

static void UpdateWatcher( WATCHER *watcher, int index )
{
    switch ( watcher->field_8 )
    {
    case 0:
        if ( watcher->field_4 == 1 )
        {
            watcher->field_8 = 1;
            watcher->field_0 = 1;
            ZAKO14Command.field_60++;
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
        switch ( ZAKO14Command.alert_mode )
        {
        case 0:
            if ( ZAKO14Command.field_10C & 0x1 )
            {
                s03d_800D42DC();
                watcher->field_4 = 2;
                watcher->field_8 = 0;
            }
            break;
        case 1:
            if ( ZAKO14Command.field_60 < 255 )
            {
                s03d_800D42DC();
                watcher->field_4 = 2;
                watcher->field_8 = 0;
            }
            break;
        }
        break;
    }
}

static int Max( int a, int b )
{
    return ( a >= b ) ? a : b;
}

static void AlertSetCom( int alert, COMMANDER *comm )
{
    if ( ( comm->alert_level - alert ) > 4 )
    {
        comm->alert_level -= 4;
    }
    else
    {
        comm->alert_level = alert;
    }

    if ( comm->alert_level < ZAKO14TOPCOMMAND.alert )
    {
        comm->alert_level = ZAKO14TOPCOMMAND.alert;
    }

    s19a_800D65BC( 0 );
}

static void ChangeAlert( COMMANDER *comm )
{
    int level;

    switch ( comm->alert_mode )
    {
    case 0:
        if ( comm->alert_level >= 255 )
        {
            comm->alert_level = 255;
            GM_AlertModeSet( 3 );
            comm->alert_mode = 1;
            GM_SeSet2( 0, 63, 42 );
            ZAKO14Command.field_60 = 0;
        }
        break;
    case 1:
        if ( comm->alert_level <= 0 )
        {
            GM_AlertModeSet( 2 );
            comm->alert_mode = 2;
            comm->alert_time = 300;
        }

        level = comm->alert_level;
        if ( level > 256 ) level = 256;
        if ( level > GM_AlertMax ) GM_AlertMax = level;
        break;
    case 2:
        if ( --comm->alert_time <= 0 )
        {
            GM_AlertModeSet( 0 );
            comm->alert_mode = 0;
            comm->alert_time = 0;
        }

        if ( comm->alert_level >= 255 )
        {
            comm->alert_level = 255;
            GM_AlertModeSet( 3 );
            comm->alert_mode = 1;
            ZAKO14Command.field_60 = 0;
        }

        level = comm->alert_time;
        if ( level > 256 ) level = 256;
        if ( level > GM_AlertMax ) GM_AlertMax = level;
        break;
    }

    ZAKO14TOPCOMMAND.mode = comm->alert_mode;
}

static void s19a_800D71C0( void )
{
}

static int s19a_800D71C8( void )
{
    return 0;
}

static void UpdateAlert( CommanderWork *work )
{
    int alert, i;

    s19a_800D71C0();
    s19a_800D71C8();

    alert = 0;

    for ( i = 0; i < ZAKO14Command.n_watchers; i++ )
    {
        if ( ZAKO14Command.watchers[ i ].field_4 == 2 )
        {
            alert = Max( alert, ZAKO14Command.watchers[ i ].work->alert_level );
        }
        else if ( ZAKO14Command.watchers[ i ].field_4 == 1 )
        {
            UpdateWatcher( &ZAKO14Command.watchers[ i ], i );
        }
    }

    AlertSetCom( alert, &ZAKO14Command );
    ChangeAlert( &ZAKO14Command );
    ChangePrio( &ZAKO14Command );

    ZAKO14Command.field_10C = 0;
}

static void UpdatePlayerPosition( void )
{
    int z1, z2;

    z1 = HZD_Zone1( GM_PlayerAddress );
    z2 = HZD_Zone2( GM_PlayerAddress );
    if ( z1 == z2 && z1 != 255 )
    {
        ZAKO14_PlayerAddress = GM_PlayerAddress;
        ZAKO14_PlayerPosition = GM_PlayerPosition;
        ZAKO14_PlayerMap = GM_PlayerMap;
    }
}

int InitWatchers( char *opt )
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

static int s19a_800D739C( void )
{
    GV_MSG *msg;

    if ( GV_ReceiveMessage( ZAKO14Command.field_0, &msg ) > 0 )
    {
        return msg->message[ 0 ];
    }

    return -1;
}

static void UpdateGameFlag( void )
{
    if ( ZAKO14_GameFlag == 1 )
    {
    }
    else if ( ZAKO14_GameFlag < 2 )
    {
        if ( ZAKO14_GameFlag == 0 )
        {
            if ( s19a_800D739C() == 1 )
            {
                ZAKO14_GameFlag = 1;
                GM_EnemyWatchCount++;
            }
        }
    }

    ZAKO14Command.time2++;
}

void s19a_800D7470( CommanderWork *work )
{
    UpdateGameFlag();
    UpdatePlayerPosition();
    UpdateAlert( work );

    ZAKO14Command.time++;
}

void s19a_800D74B0( CommanderWork *work )
{
}

void s19a_800D74B8( SVECTOR *pos )
{
    s19a_svec_800E0CC0 = *pos;
    GM_Camera.interp_mode = 2;
    GM_Camera.interp = 4;
}

