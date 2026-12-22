/* The entry tables of the SFD stream modules besides ADX audio (sfd.h): supply, system, video, video
 * output, audio output and user output. */
#ifndef DW4_CRI_SFDMODS_H
#define DW4_CRI_SFDMODS_H

#include "dw4/cri/sfd.h"

extern const SfdTrnFn SFD_tr_in_mem[];
extern const SfdTrnFn SFD_tr_sd_mps[];
extern const SfdTrnFn SFD_tr_vd_mpv[];
extern const SfdTrnFn SFD_tr_vo_manu[];
extern const SfdTrnFn SFD_tr_ao_auto_p[];
extern const SfdTrnFn SFD_tr_uo[];

#endif
