extern const char camera_aComplete_800CFF74[];
extern const char camera_aError_800CFF6C[];
extern const char camera_aFormatok_800CFF20[];
extern const char camera_aOverwriteok_800CFF2C[];
extern const char camera_dword_800CFD34[];
extern const char camera_dword_800CFD50[];
extern const char camera_dword_800CFD78[];
extern const char camera_dword_800CFD88[];
extern const char camera_dword_800CFDAC[];
extern const char camera_dword_800CFDCC[];
extern const char camera_dword_800CFDE0[];
extern const char camera_dword_800CFE08[];
extern const char camera_dword_800CFE24[];
extern const char camera_dword_800CFE3C[];
extern const char camera_dword_800CFE58[];
extern const char camera_dword_800CFE70[];
extern const char camera_dword_800CFE74[];
extern const char camera_dword_800CFE84[];
extern const char camera_dword_800CFE98[];
extern const char camera_dword_800CFEB8[];
extern const char camera_dword_800CFED4[];
extern const char camera_dword_800CFEEC[];
extern const char camera_dword_800CFF04[];
#include "menu/radio.h"
#include "common.h"
#include "menu/menuman.h"

int camera_dword_800C3218 = 0x0000530C;
int camera_dword_800C321C = 0x00000A1E;
int camera_dword_800C3220 = 0x00002AEB;
int camera_dword_800C3224 = 0x0000EFCC;
int camera_dword_800C3228 = 0x00000A24;
int camera_dword_800C322C = 0x000010FF;
int camera_dword_800C3230 = 0x000065B7;
int camera_dword_800C3234 = 0x00000A27;
int camera_dword_800C3238 = 0x00001D6A;
int camera_dword_800C323C = 0x00008272;
int camera_dword_800C3240 = 0x00000A2B;
int camera_dword_800C3244 = 0x00002245;
int camera_dword_800C3248 = 0x0000F00A;
int camera_dword_800C324C = 0x00000A30;
int camera_dword_800C3250 = 0x00001C05;
int camera_dword_800C3254 = 0x00008327;
int camera_dword_800C3258 = 0x00000A34;
int camera_dword_800C325C = 0x0000177A;
int camera_dword_800C3260 = 0x0000AA2B;
int camera_dword_800C3264 = 0x00000A37;
int camera_dword_800C3268 = 0x00001BF8;
int camera_dword_800C326C = 0x0000D137;
int camera_dword_800C3270 = 0x00000A3B;
int camera_dword_800C3274 = 0x00003122;
int camera_dword_800C3278 = 0x0000BEEA;
int camera_dword_800C327C = 0x00000A42;
int camera_dword_800C3280 = 0x000020D6;
int camera_dword_800C3284 = 0x0000FE14;
int camera_dword_800C3288 = 0x00000A47;
int camera_dword_800C328C = 0x000031BA;
int camera_dword_800C3290 = 0x0000B8E3;
int camera_dword_800C3294 = 0x00000A4E;
int camera_dword_800C3298 = 0x000023EF;
int camera_dword_800C329C = 0x00003810;
int camera_dword_800C32A0 = 0x00000A53;
int camera_dword_800C32A4 = 0x00002445;
int camera_dword_800C32A8 = 0x0000CF7C;
int camera_dword_800C32AC = 0x00000A58;
int camera_dword_800C32B0 = 0x00002E9D;
int camera_dword_800C32B4 = 0x0000CA9A;
int camera_dword_800C32B8 = 0x00000A5E;
int camera_dword_800C32BC = 0x00001FDC;
int camera_dword_800C32C0 = 0x00007D2A;
int camera_dword_800C32C4 = 0x00000A62;
int camera_dword_800C32C8 = 0x00001B3A;
int camera_dword_800C32CC = 0x0000CD2A;
int camera_dword_800C32D0 = 0x00000A66;
int camera_dword_800C32D4 = 0x000016B0;
int camera_dword_800C32D8 = 0x0000FEEC;
int camera_dword_800C32DC = 0x00000A69;
int camera_dword_800C32E0 = 0x0000180E;
int camera_dword_800C32E4 = 0x00006A76;
int camera_dword_800C32E8 = 0x00000A6D;
int camera_dword_800C32EC = 0x00002603;
int camera_dword_800C32F0 = 0x0000A8E5;
int camera_dword_800C32F4 = 0x00000A72;
int camera_dword_800C32F8 = 0x000039F5;
int camera_dword_800C32FC = 0x00007299;
int camera_dword_800C3300 = 0x00000A7A;
int camera_dword_800C3304 = 0x00002494;
int camera_dword_800C3308 = 0x000011BD;
int camera_dword_800C330C = 0x00000A7F;
int camera_dword_800C3310 = 0x00001660;
int camera_dword_800C3314 = 0x000018D0;
int camera_dword_800C3318 = 0x00000A82;
int camera_dword_800C331C = 0x000020A3;
int camera_dword_800C3320 = 0x00006ACF;
int camera_dword_800C3324 = 0x00000A87;
int camera_dword_800C3328 = 0x00001846;
int camera_dword_800C332C = 0x000061E3;
int camera_dword_800C3330 = 0x00000A8B;
int camera_dword_800C3334 = 0x00001F94;
int camera_dword_800C3338 = 0x0000D009;
int camera_dword_800C333C = 0x00000A8F;
int camera_dword_800C3340 = 0x0000166B;
int camera_dword_800C3344 = 0x00006375;
int camera_dword_800C3348 = 0x00000A92;
int camera_dword_800C334C = 0x00001E99;
int camera_dword_800C3350 = 0x000075FF;
int camera_dword_800C3354 = 0x00000A96;
int camera_dword_800C3358 = 0x0000180C;
int camera_dword_800C335C = 0x000068FA;
int camera_dword_800C3360 = 0x00000A9A;
int camera_dword_800C3364 = 0x00001891;
int camera_dword_800C3368 = 0x00007B2F;
int camera_dword_800C336C = 0x00000A9E;
int camera_dword_800C3370 = 0x00001611;
int camera_dword_800C3374 = 0x0000AC34;
int camera_dword_800C3378 = 0x00000AA1;
int camera_dword_800C337C = 0x00002603;
int camera_dword_800C3380 = 0x0000B2F0;
int camera_dword_800C3384 = 0x00000AA6;
int camera_dword_800C3388 = 0x00001593;
int camera_dword_800C338C = 0x00007CA4;
int camera_dword_800C3390 = 0x00000AA9;
int camera_dword_800C3394 = 0x000023A9;
int camera_dword_800C3398 = 0x0000FA5B;
int camera_dword_800C339C = 0x00000AAE;
int camera_dword_800C33A0 = 0x000021B1;
int camera_dword_800C33A4 = 0x000069B2;
int camera_dword_800C33A8 = 0x00000AB3;
int camera_dword_800C33AC = 0x000025FF;
int camera_dword_800C33B0 = 0x00002BCF;
int camera_dword_800C33B4 = 0x00000AB8;
int camera_dword_800C33B8 = 0x00002F26;
int camera_dword_800C33BC = 0x000068C8;
int camera_dword_800C33C0 = 0x00000ABE;
int camera_dword_800C33C4 = 0x00002606;
int camera_dword_800C33C8 = 0x000082EA;
int camera_dword_800C33CC = 0x00000AC3;
int camera_dword_800C33D0 = 0x000020E0;
int camera_dword_800C33D4 = 0x0000A791;
int camera_dword_800C33D8 = 0x00000AC8;
int camera_dword_800C33DC = 0x00002965;
int camera_dword_800C33E0 = 0x0000800A;
int camera_dword_800C33E4 = 0x00000ACE;
int camera_dword_800C33E8 = 0x00002DB5;
int camera_dword_800C33EC = 0x0000B911;
int camera_dword_800C33F0 = 0x00000AD4;
int camera_dword_800C33F4 = 0x00004043;
int camera_dword_800C33F8 = 0x0000386B;
int camera_dword_800C33FC = 0x00000ADD;
int camera_dword_800C3400 = 0x00001E0C;
int camera_dword_800C3404 = 0x000012E1;
int camera_dword_800C3408 = 0x00000AE1;
int camera_dword_800C340C = 0x000012BA;
int camera_dword_800C3410 = 0x00004B59;
int camera_dword_800C3414 = 0x00000AE4;
int camera_dword_800C3418 = 0x00003601;
Menu_Triangle camera_dword_800C341C = {295, 209, 303, 209, 299, 213, 0x80808080};
int camera_dword_800C342C = 0x00000000;
int camera_dword_800C3430 = 0xFFFFFFFF;
int camera_dword_800C3434 = 0x00000000;
int camera_dword_800C3438[6][40] = {
    {
        0x24A51421, 0x45AD3529, 0x088A5631, 0x217414EF, 0x363929D6, 0x10750C13, 0x195A14D8, 0x0EEB19BC,
        0x00012211, 0x0EA00310, 0x20000000, 0x0EC00331, 0x23210012, 0x0EB20243, 0x33332213, 0x0EA10134,
        0x44422233, 0x0EA10123, 0x34322343, 0x0ED11212, 0x24444443, 0x0EE02221, 0x24444343, 0x0EE30132,
        0x23444233, 0x0EE00133, 0x22334301, 0x0EB00123, 0x21224420, 0x0D000113, 0x22100100, 0x0A100202,
        0x32112344, 0x01100201, 0x23233200, 0x01000200, 0x02212222, 0x01000220, 0x00000000, 0x00000000,
    },
    {
        0x24A51421, 0x45AD3529, 0x088A5631, 0x217414EF, 0x363929D6, 0x10750C13, 0x195A14D8, 0x0EEB19BC,
        0x11124444, 0x02221131, 0x21000134, 0x02210222, 0x00001114, 0x00001230, 0x10000124, 0x00000241,
        0x11123234, 0x00020234, 0x43334444, 0x00010234, 0x44444444, 0x00221233, 0x44444444, 0x01011133,
        0x34444444, 0x02100123, 0x34444334, 0x01110023, 0x33444421, 0x01000012, 0x33433443, 0x00100002,
        0x23320211, 0x0B001001, 0x13333233, 0x0AC10000, 0x01333322, 0x0CB10100, 0x00000000, 0x00000000,
    },
    {
        0x24A51421, 0x45AD3529, 0x088A5631, 0x217414EF, 0x363929D6, 0x10750C13, 0x195A14D8, 0x0EEB19BC,
        0x01343023, 0x01102021, 0x13444312, 0x01001020, 0x03444301, 0x00000120, 0x22343113, 0x00010021,
        0x32211213, 0x00010012, 0x33334433, 0x00021002, 0x24444433, 0x01002002, 0x24444334, 0x02210001,
        0x23444314, 0x0B100010, 0x12444302, 0x0DA10011, 0x22344421, 0x0EBA0002, 0x22212333, 0x0EEC1001,
        0x21310100, 0x0EC10100, 0x12132344, 0x0C312200, 0x02112222, 0x04233101, 0x00000000, 0x00000000,
    },
    {
        0x2CA51C21, 0x456B3908, 0x5E3151CE, 0x217414EF, 0x363929D6, 0x10550C13, 0x151814B7, 0x19BC195A,
        0x34455555, 0x0FA12022, 0x00255300, 0x0FA12300, 0x000241CD, 0x0FA12240, 0x21000BDA, 0x0FA11234,
        0x445521CD, 0x0FB11223, 0x34455300, 0x0FDA1123, 0x33445552, 0x0FFA1122, 0x33445551, 0x0FFA1112,
        0x12344551, 0x0FFB1221, 0x31344551, 0x0FFDA122, 0x31334451, 0x0FFFA112, 0x22014451, 0x0FFFB012,
        0x24213451, 0x0FFFB111, 0x22313441, 0x0FFFB201, 0x22312341, 0x0FFFA310, 0x00000000, 0x00000000,
    },
    {
        0x14A90425, 0x35B1252D, 0x088A4635, 0x217414EF, 0x363929D6, 0x49035844, 0x2A4139A2, 0x1E8316E0,
        0x10013444, 0x0E021020, 0x12221234, 0x0A010031, 0x00012224, 0x00000032, 0x10001224, 0x00200030,
        0x10022324, 0x00410332, 0x32233434, 0x00210333, 0x44444444, 0x00110233, 0x44444444, 0x0A010133,
        0x44444434, 0x0CA10133, 0x34444432, 0x0ECBA023, 0x34433443, 0x0EEDD013, 0x33421211, 0x0EEED102,
        0x23333222, 0x0EEEC101, 0x12334310, 0x0EED0100, 0x01233444, 0x0EEA1002, 0x00000000, 0x00000000,
    },
    {
        0x14A90425, 0x35B1252D, 0x088A4635, 0x217414EF, 0x363929D6, 0x44693427, 0x60CD508B, 0x64896CEF,
        0x11001123, 0x0ED00210, 0x10000003, 0x0EB01100, 0x11201013, 0x0B200210, 0x12212124, 0x0B020221,
        0x22322234, 0x0C211123, 0x44322144, 0x0DB10123, 0x33321234, 0x0EC01012, 0x23211023, 0x0EEB0112,
        0x22122102, 0x0EED1121, 0x21222332, 0x0EED2122, 0x10121100, 0x0EEC0122, 0x10123433, 0x0EEA0021,
        0x12222100, 0x0EC00021, 0x01221111, 0x0EA00102, 0x22222333, 0x0B000301, 0x00000000, 0x00000000,
    },
};
char camera_dword_800C37F8[24] = "BISLPM-99999        ";
const char *camera_dword_800C3810[12] = {camera_dword_800CFE70, camera_dword_800CFE58, camera_dword_800CFE3C, camera_dword_800CFE24, camera_dword_800CFE08, camera_dword_800CFDE0, camera_dword_800CFDCC, camera_dword_800CFDAC, camera_dword_800CFD88, camera_dword_800CFD78, camera_dword_800CFD50, camera_dword_800CFD34};











const char *camera_dword_800C3840[12] = {camera_dword_800CFE70, camera_dword_800CFED4, camera_dword_800CFEB8, camera_dword_800CFE24, camera_dword_800CFE98, camera_dword_800CFDE0, camera_dword_800CFE84, camera_dword_800CFDAC, camera_dword_800CFD88, camera_dword_800CFE74, camera_dword_800CFD50, camera_dword_800CFD34};











const char *camera_dword_800C3870[2] = {camera_dword_800CFF04, camera_dword_800CFEEC};

const char *camera_dword_800C3878[2] = {camera_aOverwriteok_800CFF2C, camera_aFormatok_800CFF20};

int camera_dword_800C3880 = 0xFFFFFFFF;
int camera_dword_800C3884 = 0x00000000;
const char *camera_dword_800C3888[5] = {0, 0, camera_aComplete_800CFF74, 0, camera_aError_800CFF6C};




int camera_dword_800C389C = 0x010403C0;
int camera_dword_800C38A0 = 0x004C003F;
Menu_Triangle camera_dword_800C38A4 = {155, 79, 160, 74, 165, 79, 0x80808080};
Menu_Triangle camera_dword_800C38B4 = {156, 184, 160, 188, 164, 184, 0x80808080};

extern const char camera_aMemorycard_800D001C[];
extern const char camera_aMemorycard_800D002C[];
extern const char camera_aNo_800D0090[];
extern const char camera_aYes_800D0094[];

const char *gMemoryCardNames_800C38C4[] = {camera_aMemorycard_800D002C, camera_aMemorycard_800D001C, camera_aYes_800D0094, camera_aNo_800D0090};

int camera_dword_800C38D4 = 0x8F826382;
int camera_dword_800C38D8 = 0x8B828382;
int camera_dword_800C38DC = 0x00000000;
int camera_dword_800C38E0 = 0x01000043;
int camera_dword_800C38E4 = 0x800D0148;
int camera_dword_800C38E8 = 0x800C80E4;
int camera_dword_800C38EC = 0x800C8208;
int camera_dword_800C38F0 = 0x800C8234;
int camera_dword_800C38F4 = 0x0240022E;
int camera_dword_800C38F8 = 0x045F023A;
int camera_dword_800C38FC = 0x063F0221;
int camera_dword_800C3900 = 0x062D062B;
int camera_dword_800C3904 = 0x062A062F;
int camera_dword_800C3908 = 0x037D037B;
int camera_dword_800C390C = 0x00000000;
int camera_dword_800C3910 = 0x800CFF04;
int camera_dword_800C3914 = 0x800CFD78;
int camera_dword_800C3918 = 0x800D03A0;
int camera_dword_800C391C = 0x800CFE58;
int camera_dword_800C3920 = 0x800D0384;
int camera_dword_800C3924 = 0x800CFE3C;
int camera_dword_800C3928 = 0x800CFE3C;

const char camera_aOutx_800CFAB4[] = "out = %x\n";
const char camera_aChecktextureid_800CFAC0[] = "Check Texture Id\n";
const char camera_aThisidisexistsoiclearthisid_800CFAD4[] = "This Id is Exist. So I clear This ID!\n";
const char camera_aThisidisnotexist_800CFAFC[] = "This Id is not Exist!\n";
const char camera_aTextureloadimagefinish_800CFB14[] = "Texture LoadImage Finish!\n";
const char camera_aCamexflush_800CFB30[] = "cam_ex_flush";
const char camera_aThisissinreiphoto_800CFB40[] = "This is Sinrei Photo!\n";
const char camera_aSinreinod_800CFB58[] = "Sinrei No = %d\n";
const char camera_aThisphotodataisfirst_800CFB68[] = "This Photo Data is First\n";
const char camera_aThisphotodataischanged_800CFB84[] = "This Photo Data is Changed\n";
const char camera_aPhotonamenod_800CFBA0[] = "photo name no = %d\n";
const char camera_aPhotonames_800CFBB4[] = "photo name = %s\n";
const char camera_aPhotonod_800CFBC8[] = "photo_no = %d\n";
const char camera_aHeaderx_800CFBD8[] = "header = %x\n";
const char camera_aSinreid_800CFBE8[] = "sinrei = %d\n";
const char camera_aRdgdbd_800CFBF8[] = "r = %d g = %d b = %d\n";
const char camera_aPrdpgdpbd_800CFC10[] = "pr = %d pg = %d pb = %d\n";
const char camera_aCompresx_800CFC2C[] = "comp_res = %x\n";
int SECTION(".bss") camera_dword_800D0700;
int SECTION(".bss") camera_dword_800D0704;
int SECTION(".bss") camera_dword_800D0708;
int SECTION(".bss") camera_dword_800D070C;
int SECTION(".bss") camera_dword_800D0710;
int SECTION(".bss") camera_dword_800D0714;
int SECTION(".bss") camera_dword_800D0718;
int SECTION(".bss") camera_dword_800D071C;
int SECTION(".bss") camera_dword_800D0720;
int SECTION(".bss") camera_dword_800D0724;
int SECTION(".bss") camera_dword_800D0728;
int SECTION(".bss") camera_dword_800D072C;
void* SECTION(".bss") camera_dword_800D0730;
int SECTION(".bss") camera_dword_800D0734;
int SECTION(".bss") camera_dword_800D0738;
int SECTION(".bss") camera_dword_800D073C;
int SECTION(".bss") camera_dword_800D0740[2];
MEM_CARD *SECTION(".bss") camera_dword_800D0748[2];
SELECT_INFO *SECTION(".bss") camera_dword_800D0750;
SELECT_INFO *SECTION(".bss") camera_dword_800D0754;
SELECT_INFO *SECTION(".bss") camera_dword_800D0758;
int SECTION(".bss") camera_dword_800D075C;
int SECTION(".bss") camera_dword_800D0760;
int SECTION(".bss") camera_dword_800D0764;
int SECTION(".bss") camera_dword_800D0768;
SELECT_INFO *SECTION(".bss") camera_dword_800D076C;
int SECTION(".bss") camera_dword_800D0770;
int SECTION(".bss") camera_dword_800D0774;
int SECTION(".bss") camera_dword_800D0778;
int SECTION(".bss") camera_dword_800D077C;
int SECTION(".bss") camera_sprt_800D0780;
int SECTION(".bss") camera_dword_800D0784;
int SECTION(".bss") camera_dword_800D0788;
int SECTION(".bss") camera_dword_800D078C;
int SECTION(".bss") camera_dword_800D0790;
