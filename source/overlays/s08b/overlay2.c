#include "anime/animconv/anime.h"
#include "common.h"

#include <libgte.h>

int s08b_dword_800C3380 = 0x800E3714;
int s08b_dword_800C3384 = 0x1F9F6F10;
int s08b_dword_800C3388 = 0x00007FDF;
int s08b_dword_800C338C = 0x000000FF;
int s08b_dword_800C3390 = 0x05DC012C;
int s08b_dword_800C3394 = 0x0000012C;
int s08b_dword_800C3398 = 0x00000000;
int s08b_dword_800C339C = 0x0000FC18;
int s08b_dword_800C33A0 = 0x00020000;
int s08b_dword_800C33A4 = 0x000A0012;
int s08b_dword_800C33A8 = 0x00030028;
int s08b_dword_800C33AC = 0x00050004;
int s08b_dword_800C33B0 = 0x00000001;
short s08b_dword_800C33B4[2] = {0xB, 0xC};
short s08b_dword_800C33B8[4] = {0x13, 0x14, 0x15, 0x16};
int s08b_dword_800C33C0 = 0x001E0022;
int s08b_dword_800C33C4 = 0x00180017;
int s08b_dword_800C33C8 = 0x001C001B;
int s08b_dword_800C33CC = 0x000D002B;
int s08b_dword_800C33D0 = 0x000F000E;
int s08b_dword_800C33D4 = 0x001A0019;
int s08b_dword_800C33D8 = 0x00240023;
int s08b_dword_800C33DC = 0x00260025;
int s08b_dword_800C33E0 = 0x00210020;
short s08b_dword_800C33E4[2] = {0x27, 0x19};
int s08b_dword_800C33E8 = 0x002A0029;
int s08b_dword_800C33EC = 0x002D002C;
SVECTOR s08b_dword_800C33F0 = {0, 0, 0, 0};
int s08b_dword_800C33F8 = 0x00000000;
int s08b_dword_800C33FC = 0x00000064;
int s08b_dword_800C3400 = 0x0000FC00;
int s08b_dword_800C3404 = 0x00000000;
SVECTOR s08b_dword_800C3408 = {0, 0, 100, 0};
SVECTOR s08b_dword_800C3410 = {-1024, 0, 0, 0};
int s08b_dword_800C3418 = 0x800CD614;
int s08b_dword_800C341C = 0x800CD690;
int s08b_dword_800C3420 = 0x800CD770;
int s08b_dword_800C3424 = 0x800CD808;
int s08b_dword_800C3428 = 0x800CD87C;
int s08b_dword_800C342C = 0x800CD8D8;
int s08b_dword_800C3430 = 0xFE0C0005;
int s08b_dword_800C3434 = 0x00000050;
int s08b_dword_800C3438 = 0x00000000;
int s08b_dword_800C343C = 0x00000000;
int s08b_dword_800C3440 = 0x00000000;
int s08b_dword_800C3444 = 0x00000000;
int s08b_dword_800C3448 = 0x00000000;
int s08b_dword_800C344C = 0x00000000;
int s08b_dword_800C3450 = 0x00000000;
int s08b_dword_800C3454 = 0x00000012;
int s08b_dword_800C3458 = 0x03E807D0;
int s08b_dword_800C345C = 0x00000000;
int s08b_dword_800C3460 = 0x03E80FA0;
int s08b_dword_800C3464 = 0x00001770;
int s08b_dword_800C3468 = 0x03E8E0C0;
int s08b_dword_800C346C = 0x0000F060;
int s08b_dword_800C3470 = 0x03E81838;
int s08b_dword_800C3474 = 0x00000000;
int s08b_dword_800C3478 = 0x03E807D0;
int s08b_dword_800C347C = 0x00000000;
int s08b_dword_800C3480 = 0x03E8F63C;
int s08b_dword_800C3484 = 0x00000000;
int s08b_dword_800C3488 = 0x03E8D508;
int s08b_dword_800C348C = 0x0000F736;
int s08b_dword_800C3490 = 0x03E8E4A8;
int s08b_dword_800C3494 = 0x000001F4;
int s08b_dword_800C3498 = 0x03E80DAC;
int s08b_dword_800C349C = 0x0000FE0C;
int s08b_dword_800C34A0 = 0x03E80DAC;
int s08b_dword_800C34A4 = 0x00001770;
int s08b_dword_800C34A8 = 0x03E8E4A8;
int s08b_dword_800C34AC = 0x00001770;
int s08b_dword_800C34B0 = 0x03E8FC18;
int s08b_dword_800C34B4 = 0x000007D0;
int s08b_dword_800C34B8 = 0x03E80FA0;
int s08b_dword_800C34BC = 0x00001964;
int s08b_dword_800C34C0 = 0x03E8EA84;
int s08b_dword_800C34C4 = 0x0000FA24;
int s08b_dword_800C34C8 = 0x03E80BB8;
int s08b_dword_800C34CC = 0x0000F63C;
int s08b_dword_800C34D0 = 0x03E8E890;
int s08b_dword_800C34D4 = 0x0000FA24;
int s08b_dword_800C34D8 = 0x03E807D0;
int s08b_dword_800C34DC = 0x0000FA24;
int s08b_dword_800C34E0 = 0x03E8FA24;
int s08b_dword_800C34E4 = 0x00000BB8;
int s08b_dword_800C34E8 = 0x03E8E4A8;
int s08b_dword_800C34EC = 0x0000157C;
int s08b_dword_800C34F0 = 0x03E80FA0;
int s08b_dword_800C34F4 = 0x00001194;
int s08b_dword_800C34F8 = 0x03E8EE6C;
int s08b_dword_800C34FC = 0x0000F830;
int s08b_dword_800C3500 = 0x03E80000;
int s08b_dword_800C3504 = 0x000007D0;
int s08b_dword_800C3508 = 0x03E803E8;
int s08b_dword_800C350C = 0x0000F830;
int s08b_dword_800C3510 = 0x0010000A;
int s08b_dword_800C3514 = 0x002D000D;
typedef struct _NinjaRouteChoice
{
    unsigned char point;
    signed char next[3];
} NinjaRouteChoice;
NinjaRouteChoice s08b_dword_800C3518[20] = {
    {0, {10, 23, 30}},
    {2, {5, 34, -1}},
    {4, {6, 14, -1}},
    {5, {2, 34, -1}},
    {6, {4, 14, -1}},
    {8, {12, 33, 35}},
    {10, {0, 23, 30}},
    {12, {8, 33, 35}},
    {14, {4, 6, -1}},
    {16, {18, 28, -1}},
    {18, {16, 28, -1}},
    {23, {0, 10, 30}},
    {28, {16, 18, -1}},
    {29, {31, 32, -1}},
    {30, {0, 10, 23}},
    {31, {29, 32, -1}},
    {32, {29, 31, -1}},
    {33, {8, 12, 35}},
    {34, {2, 5, -1}},
    {35, {8, 12, 33}}
};
int s08b_dword_800C3568 = 0x03E80FA0;
int s08b_dword_800C356C = 0x00001770;
int s08b_dword_800C3570 = 0x03E80BB8;
int s08b_dword_800C3574 = 0x0000FC18;
int s08b_dword_800C3578 = 0x03E8E2B4;
int s08b_dword_800C357C = 0x00001964;
int s08b_dword_800C3580 = 0x03E8E2B4;
int s08b_dword_800C3584 = 0x0000FA24;
int s08b_dword_800C3588 = 0x00000000;
int s08b_dword_800C358C = 0x07D0F830;
int s08b_dword_800C3590 = 0x0000FB1E;
int s08b_dword_800C3594 = 0x0000004A;
extern const char s08b_dword_800E3C48[];
extern const char s08b_dword_800E3DAC[];
extern const char s08b_dword_800E3EB0[];
extern const char s08b_dword_800E3FB4[];

ANIMATION      s08b_dword_800C3598 = {0xDCD3, 1, 1, 1, 1, 500, 1, 80, 80, 0, 0, (char *)s08b_dword_800E3C48};
ANIMATION      s08b_dword_800C35B4 = {0xFAD3, 1, 1, 1, 1, 500, 1, 80, 80, 0, 0, (char *)s08b_dword_800E3DAC};
ANIMATION      s08b_dword_800C35D0 = {0xFAD3, 1, 1, 1, 1, 500, 1, 80, 80, 0, 0, (char *)s08b_dword_800E3EB0};
ANIMATION      s08b_dword_800C35EC = {0x1968, 1, 1, 1, 1, 0, 1, 70, 70, 255, 0, (char *)s08b_dword_800E3FB4};
unsigned short s08b_dword_800C3608[4] = {0xDCD3, 0xFAD3, 0x1968, 0};

int s08b_dword_800C3610 = 0x00000000;

const char s08b_aNinja_800E3714[] = "NINJA";

int SECTION(".bss") s08b_dword_800E4314;
int SECTION(".bss") s08b_dword_800E4318;
int SECTION(".bss") s08b_dword_800E431C;
int SECTION(".bss") s08b_dword_800E4320;
int SECTION(".bss") s08b_dword_800E4324;
int SECTION(".bss") s08b_dword_800E4328;
int SECTION(".bss") s08b_dword_800E432C;
int SECTION(".bss") s08b_dword_800E4330;
int SECTION(".bss") s08b_dword_800E4334;
int SECTION(".bss") s08b_dword_800E4338;
int SECTION(".bss") s08b_dword_800E433C;
int SECTION(".bss") s08b_dword_800E4340;
