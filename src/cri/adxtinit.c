/* CRI ADXT start-up: ADXT_Init starts every library ADXT stands on and hands the servers to SVM's threads, or to one
 * server for the main loop when no threads were set up. Also the header writer of Sofdec's audio. */
#include "dw4/cri/cri_adxt.h"
#include <string.h>
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/dtx.h"

#define ADXT_VSYNC_SVR_ID 1     /* ADXT's place among the V-sync servers */
#define ADXT_ENC_OBUF_LEN 1024
#define ADXT_ENC_IBUF_LEN 32    /* per channel */

static char adxt_obj_tag[] = "MARK:adxt_obj";
int adxt_init_cnt = 0;
int adxt_init_reserved = 0; /* no function reads it */
int adxt_svr_id = 0;
int adxt_thrd_svr_sw = 1;
int adxt_output_mono = 0;
int adxt_fssvr_id = 0;
int adxt_vsync_cnt = 0;
AdxtObj adxt_obj[ADXT_MAX_OBJ] = {0};
/* what the encoder of ADXT_InsertHdrSfa writes and reads */
char adxt_enc_obuf[ADXT_ENC_OBUF_LEN] = {0};
char adxt_enc_ibuf[2 * ADXT_ENC_IBUF_LEN] = {0};
static char *volatile adxt_build_ref;

/* Whether ADXT_Init uses the threads of ADXM_SetupThrd. */
void ADXT_ConfigVsyncSvr(int sw)
{
    adxt_thrd_svr_sw = sw;
}

void adxini_rnaerr_cbfn(void *obj, char *message)
{
    ADXERR_CallErrFunc1(message);
}

void adxini_lscerr_cbfn(void *obj, const char *message)
{
    ADXERR_CallErrFunc1(message);
}

void ADXT_VsyncProc(void)
{
    adxt_vsync_cnt += 1;

    ADXT_ExecServer();
}

int adxt_exec_main_thrd(void *obj)
{
    LSC_ExecServer();
    return 0;
}

int adxt_exec_tsvr(void *obj);
int adxt_exec_fssvr(void *obj);

int adxt_exec_main_nothrd(void *obj)
{
    adxt_exec_tsvr(0);
    adxt_exec_fssvr(0);
    adxt_exec_main_thrd(0);
    return 0;
}

int adxt_exec_tsvr(void *obj)
{
    ADXT_ExecServer();
    return 0;
}

int adxt_exec_fssvr(void *obj)
{
    ADXT_ExecFsSvr();
    return 0;
}

void ADXT_Init(void)
{
    adxt_build_ref = "\nADXT/PS2EE Ver.9.31s281 Build:Oct  6 2004 11:47:30\n\0Append: GCC2096 SCE2810\n";

    if (adxt_init_cnt == 0) {
        ADXCRS_Init();
        ADXCRS_Lock();
        SJUNI_Init();
        SJRBF_Init();
        SJMEM_Init();
        ADXERR_Init();
        ADXSTM_Init();
        ADXSJD_Init();
        ADXF_Init();
        ADXRNA_Init();
        LSC_Init();
        SVM_Init();
        ADXRNA_EntryErrFunc(adxini_rnaerr_cbfn, 0);
        LSC_EntryErrFunc(adxini_lscerr_cbfn, 0);
        memset(adxt_obj, 0, sizeof(adxt_obj));
        if (ADXM_IsSetupThrd() == 1 && adxt_thrd_svr_sw == 1) {
            SVM_SetCbSvrId(SVM_SVTYPE_VSYNC, ADXT_VSYNC_SVR_ID, adxt_exec_tsvr, 0);
            adxt_fssvr_id = SVM_SetCbSvr(SVM_SVTYPE_FS, adxt_exec_fssvr, 0);
            adxt_svr_id = SVM_SetCbSvr(SVM_SVTYPE_MAIN, adxt_exec_main_thrd, 0);
        } else {
            adxt_svr_id = SVM_SetCbSvr(SVM_SVTYPE_MAIN, adxt_exec_main_nothrd, 0);
        }
        *(volatile int *)&adxt_vsync_cnt = 0;
        adxt_output_mono = 0;
        ADXT_SetDefSvrFreq(ADXT_DEF_SVRFREQ);
        ADXCRS_Unlock();
    }
    adxt_init_cnt++;
}

void ADXT_ResetLibrary(void)
{
    adxt_init_cnt = 0;

    ADXT_Init();
}

void ADXT_Finish(void)
{
    if (--adxt_init_cnt == 0) {
        dtx_send_sw = 0;
        ADXT_DestroyAll();
        ADXRNA_Finish();
        ADXF_Finish();
        ADXSTM_Finish();
        LSC_Finish();
        ADXCRS_Lock();
        SVM_DelCbSvr(SVM_SVTYPE_VSYNC, ADXT_VSYNC_SVR_ID);
        SVM_DelCbSvr(SVM_SVTYPE_FS, adxt_fssvr_id);
        SVM_DelCbSvr(SVM_SVTYPE_MAIN, adxt_svr_id);
        SVM_Finish();
        ADXSJD_Finish();
        ADXERR_Finish();
        SJMEM_Finish();
        SJRBF_Finish();
        SJUNI_Finish();
        ADXCRS_Unlock();
        dtx_send_sw = 1;
    }
}

/* Puts an ADX header in front of headerless data: runs the encoder on silence until it has written its header and
 * copies that into the input. */
void ADXT_InsertHdrSfa(AdxtObj *adxt, int nch, int sfreq, int nsmpl)
{
    SjObj *sjpcm[2];
    SjChunk ckhdr;
    SjChunk cki;
    SjObj *sjhdr;
    SjObj *sji;
    AdxEnc *enc;

    ADXSJE_Init();
    sjhdr = SJRBF_Create(adxt_enc_obuf, ADXT_ENC_OBUF_LEN, 0);
    sjpcm[0] = SJMEM_Create(adxt_enc_ibuf, ADXT_ENC_IBUF_LEN);
    sjpcm[1] = SJMEM_Create(adxt_enc_ibuf + ADXT_ENC_IBUF_LEN, ADXT_ENC_IBUF_LEN);
    sji = adxt->sji;
    enc = ADXSJE_Create(2, sjpcm, sjhdr);
    ADXSJE_SetConfigSfa(enc, nch, sfreq, nsmpl);
    ADXSJE_Start(enc);
    ADXSJE_ExecServer();
    SJ_GetChunk(sjhdr, SJ_LIN_DATA, ADXT_ENC_OBUF_LEN, &ckhdr);
    if (ckhdr.len == 0) {
        for (;;) {
        }
    }
    SJ_GetChunk(sji, SJ_LIN_FREE, ckhdr.len, &cki);
    if (cki.len < ckhdr.len) {
        for (;;) {
        }
    }
    memcpy(cki.data, ckhdr.data, ckhdr.len);
    SJ_PutChunk(sjhdr, SJ_LIN_FREE, &ckhdr);
    SJ_PutChunk(sji, SJ_LIN_DATA, &cki);
    ADXSJE_Stop(enc);
    ADXSJE_Destroy(enc);
    SJ_Destroy(sjhdr);
    SJ_Destroy(sjpcm[1]);
    SJ_Destroy(sjpcm[0]);
    ADXSJE_Finish();
}
