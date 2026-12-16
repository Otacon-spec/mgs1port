#ifndef MGS_LOG_H
#define MGS_LOG_H
#include <stdio.h>
void MGS_LogPrintf(const char *fmt, ...);
#define MGS_LOG(...)  MGS_LogPrintf("[MGS] " __VA_ARGS__)
#define MGS_WARN(...) MGS_LogPrintf("[MGS WARN] " __VA_ARGS__)
#endif
