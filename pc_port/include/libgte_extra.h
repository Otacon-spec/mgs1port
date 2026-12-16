/* PSY-Q libgte prototypes missing from PsyCross (implemented in src/libgte_extra.c). */
#ifndef MGS_LIBGTE_EXTRA_H
#define MGS_LIBGTE_EXTRA_H
#include <libgte.h>
VECTOR *Square0(VECTOR *v0, VECTOR *v1);
void    OuterProduct12(VECTOR *v0, VECTOR *v1, VECTOR *v2);
long    VectorNormal(VECTOR *v0, VECTOR *v1);
long    VectorNormalSS(SVECTOR *v0, SVECTOR *v1);
MATRIX *RotMatrixYXZ_gte(SVECTOR *r, MATRIX *m);
void    ReadRotMatrix(MATRIX *m);
#endif
