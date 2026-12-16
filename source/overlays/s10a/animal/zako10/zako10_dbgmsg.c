/*
 * Debug output of the zako10 route/node walker (zako10_t3.c) and the eyeflash
 * texture name it spawns.  Kept in one object with an explicit size so the
 * block lands unchanged in the retail .rdata: s10a_dword_800E3CE0 + 0x0C,
 * + 0x38 and + 0x48 are the format strings used as "%d" printfs.
 */
const char s10a_dword_800E3CE0[ 0x5D ] =
    "kirari01\0\0\0\0"
    "c_root= %d root %d pat %d n_points = %d \n\0\0\0"
    "action = 0x%x \n\0"
    " Root Change !!\n";
