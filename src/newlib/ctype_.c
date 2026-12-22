/* ctype_.c - the character class table of <ctype.h>. The file has no code. */
#include <ctype.h>

/* <ctype.h> has the other class bits; this one marks the space, which prints and is not punctuation */
#define _B 0200

/* entry 0 is EOF's, entry c + 1 the classes of character c; 128 to 255 have none */
const char _ctype_[1 + 256] = {
    0,
    _C, _C, _C, _C, _C, _C, _C, _C,
    _C, _S|_C, _S|_C, _S|_C, _S|_C, _S|_C, _C, _C,
    _C, _C, _C, _C, _C, _C, _C, _C,
    _C, _C, _C, _C, _C, _C, _C, _C,
    _S|_B, _P, _P, _P, _P, _P, _P, _P,
    _P, _P, _P, _P, _P, _P, _P, _P,
    _N, _N, _N, _N, _N, _N, _N, _N,
    _N, _N, _P, _P, _P, _P, _P, _P,
    _P, _U|_X, _U|_X, _U|_X, _U|_X, _U|_X, _U|_X, _U,
    _U, _U, _U, _U, _U, _U, _U, _U,
    _U, _U, _U, _U, _U, _U, _U, _U,
    _U, _U, _U, _P, _P, _P, _P, _P,
    _P, _L|_X, _L|_X, _L|_X, _L|_X, _L|_X, _L|_X, _L,
    _L, _L, _L, _L, _L, _L, _L, _L,
    _L, _L, _L, _L, _L, _L, _L, _L,
    _L, _L, _L, _P, _P, _P, _P, _C,
};
