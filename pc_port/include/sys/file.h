/* PSX <sys/file.h> (PsyQ 4.4) for the memory card code: PSX BIOS open flags. */
#ifndef MGS_PC_SYS_FILE_H
#define MGS_PC_SYS_FILE_H
#undef O_RDONLY
#undef O_WRONLY
#undef O_RDWR
#undef O_CREAT
#undef O_NOWAIT
#undef FREAD
#undef FWRITE
#undef FASYNC
#define FREAD    0x0001
#define FWRITE   0x0002
#define FNBLOCK  0x0004
#define FRLOCK   0x0010
#define FWLOCK   0x0020
#define FAPPEND  0x0100
#define FCREAT   0x0200
#define FTRUNC   0x0400
#define FSCAN    0x1000
#define FRCOM    0x2000
#define FNBUF    0x4000
#define FASYNC   0x8000
#define O_RDONLY FREAD
#define O_WRONLY FWRITE
#define O_RDWR   (FREAD|FWRITE)
#define O_CREAT  FCREAT
#define O_NOBUF  FNBUF
#define O_NBLOCK FNBLOCK
#define O_NOWAIT FASYNC
#ifndef SEEK_SET
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#endif
#endif
