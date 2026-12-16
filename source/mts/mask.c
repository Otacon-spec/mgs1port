// I think this object was originally implemented in assembly.
//
// mask.obj in 5thMix's MTS builds have no source filename (as GCC inserts
// a .file directive in the assembly output) and PSY-Q object parsers usually
// complain about an unknown record type or some other bullshit.

void SetExMask()
{
    // unknown psyq-specific debug function ?
#ifndef MGS_PC_PORT
    __asm__("break 1030");
#endif
}

void *mts_get_bss_tail(void)
{
    // linker-defined symbol
    extern unsigned char _bss_orgend[];

#ifdef MGS_PC_PORT
    /* The PC link has its own layout; hand out the PSX overlay base, which
     * lies in the emulated PSX RAM, so stage binaries still load there. */
    return (void *)0x800C3208;
#else
    return (void *)_bss_orgend;
#endif
}
