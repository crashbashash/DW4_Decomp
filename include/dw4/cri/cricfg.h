/* CRI CFG: a small table of named integer settings the other CRI libraries read at start-up;
 * src/cri/cricfg.c. */
#ifndef DW4_CRI_CRICFG_H
#define DW4_CRI_CRICFG_H

#ifdef __cplusplus
extern "C" {
#endif

/* What the calls return, 0 for success. */
enum CriCfgErr {
    CRICFG_ERR_INIT = -1,   /* CRICFG_Init has not been called */
    CRICFG_ERR_FULL = -2,
    CRICFG_ERR_NAME = -3    /* no such setting */
};

void CRICFG_Init(void);
void CRICFG_Finish(void);
int CRICFG_Write(const char *name, int value);
int CRICFG_Read(const char *name, int *value);

#ifdef __cplusplus
}
#endif

#endif
