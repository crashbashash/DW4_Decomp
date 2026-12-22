#ifndef DW4_P2_P2VU1SYMBOLS_H
#define DW4_P2_P2VU1SYMBOLS_H

#ifdef __cplusplus
extern "C" {
#endif

void p2CloseVu1Symbols(void);
int p2OpenVu1Symbols(const char *path, int base);
int p2FindVu1Symbol(const char *name);

#ifdef __cplusplus
}
#endif

#endif
