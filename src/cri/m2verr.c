/* CRI M2V: the error record of the library and of each handle. */
#include "dw4/cri/m2v.h"
#include "dw4/cri/mpv.h"

void M2VERR_InitErrInf(M2vErrInf *inf);
int m2verr_SetCodeSub(M2vErrInf *inf, int code);

static M2vErrInf m2verrinf = {0};

void M2VERR_Init(void)
{
    M2VERR_InitErrInf(&m2verrinf);
}

void M2VERR_InitErrInf(M2vErrInf *inf)
{
    inf->func = 0;
    inf->obj = 0;
    inf->code = 0;
    inf->reserved[0] = 0;
    inf->reserved[1] = 0;
}

/* The function to be called with obj when the handle has an error. */
void M2V_SetErrFunc(M2vObj *hn, int (*func)(void *obj), void *obj)
{
    M2vErrInf *inf;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(MPV_FN_SET_ERR_FUNC));
        return;
    }
    inf = &hn->err;
    inf->func = func;
    inf->obj = obj;
}

/* The handle's last error and its error function. */
void M2V_GetErrInf(M2vObj *hn, M2vErrInf *inf)
{
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(MPV_FN_GET_ERR_INF));
        return;
    }
    *inf = hn->err;
}

int M2VERR_SetCode(M2vObj *hn, int code)
{
    if (hn == 0) {
        m2verr_SetCodeSub(&m2verrinf, code);
    } else {
        m2verr_SetCodeSub(&hn->err, code);
    }
    return code;
}

int m2verr_SetCodeSub(M2vErrInf *inf, int code)
{
    inf->code = code;
    if (code != 0) {
        code = (int)inf->func;
        if (code != 0) {
            code = inf->func(inf->obj);
        }
    }
    return code;
}
