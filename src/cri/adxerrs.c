/* CRI ADXERR: the error report of the ADX libraries: a message goes to the application's callback and to SVM's. */
#include <string.h>
#include "dw4/cri/svm.h"
#include "dw4/cri/adxerrs.h"

#define ADXERR_MSG_SIZE 256

AdxErrFunc adxerr_func = 0;
void *adxerr_obj = 0;
char adxerr_msg[ADXERR_MSG_SIZE] = {0};
#define ADXERR_ITOA_DIGITS 32
static char adxerr_digits[ADXERR_ITOA_DIGITS];  /* nothing writes it; see ADXERR_ItoA */

void ADXERR_Init(void)
{
    memset(adxerr_msg, 0, sizeof(adxerr_msg));
    adxerr_func = 0;
    adxerr_obj = 0;
}

void ADXERR_Finish(void)
{
    memset(adxerr_msg, 0, sizeof(adxerr_msg));
    adxerr_func = 0;
    adxerr_obj = 0;
}

void ADXERR_EntryErrFunc(AdxErrFunc func, void *obj)
{
    adxerr_func = func;
    adxerr_obj = obj;
    SVM_SetCbErr(func, obj);
}

void ADXERR_CallErrFunc1(const char *msg)
{
    strncpy(adxerr_msg, msg, ADXERR_MSG_SIZE - 1);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}

void ADXERR_CallErrFunc2(const char *code, const char *msg)
{
    strncpy(adxerr_msg, code, ADXERR_MSG_SIZE - 1);
    strncat(adxerr_msg, msg, ADXERR_MSG_SIZE - 1);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}

/* Meant to write value in decimal. A bug of the original: the digits go to text instead of adxerr_digits, which stays
 * empty, so text always ends up as an empty string. */
void ADXERR_ItoA(int value, char *text, int size)
{
    int i;
    int len;

    for (i = 0; i < ADXERR_ITOA_DIGITS; i++) {
        text[i] = value % 10;
        value /= 10;
        if (value == 0) {
            text[i] = 0;
            break;
        }
    }
    len = strlen(adxerr_digits);
    if (len >= size - 1) {
        len = size - 1;
    }
    for (i = 0; i < len; i++) {
        text[i] = adxerr_digits[len - 1 - i];
    }
    text[i] = 0;
}

/* Meant to write both numbers with a space between them. The size handed on for the second is taken from the size of the
 * pointer text, 4, not from size. */
void ADXERR_ItoA2(int value1, int value2, char *text, int size)
{
    ADXERR_ItoA(value1, text, size);
    strncat(text, " ", (size - strlen(text)) - 1);
    ADXERR_ItoA(value2, text + strlen(text), sizeof(text) - strlen(text));
}
