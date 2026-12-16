/* Force-included into PsyCross sources for the Emscripten build: PsyCross'
 * include/psx/strings.h (a PSX-SDK stub) shadows the libc header. */
#ifdef __cplusplus
extern "C" {
#endif
int strcasecmp(const char *, const char *);
int strncasecmp(const char *, const char *, unsigned long);
#ifdef __cplusplus
}
#endif

/* PSX-exact primitive tags have no PGXP index slot; PGXP is compiled out
 * (USE_PGXP=0), so alias the only reader to an existing field. */
#if defined(USE_EXTENDED_PRIM_POINTERS) && !USE_EXTENDED_PRIM_POINTERS
#define pgxp_index len
#endif
