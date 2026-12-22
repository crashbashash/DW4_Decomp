/* CRI ADXRNA: the ADX renderer interface, which on the PS2 forwards nearly every call to PS2RNA. A few do nothing here, and
 * ADXRNA_GetStat, which it does not have, stops the game. */
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxmsg.h"

void ADXPS2_SetupVoice(int nste, int nmono)
{
    PS2RNA_SetupVoice(nste, nmono);
}

/* Samples of a voice waiting on the EE (sjtmp) and on the IOP (sjiop), and the room there. */
unsigned int ADXPS2_GetNumDataSjtmp(AdxtObj *adxt, int ch)
{
    SjObj *sj = adxt->rna->psj[ch]->sjuni;

    return (unsigned int)SJ_GetNumData(sj, SJ_LIN_DATA) >> 1;
}

unsigned int ADXPS2_GetNumRoomSjtmp(AdxtObj *adxt, int ch)
{
    SjObj *sj = adxt->rna->psj[ch]->sjuni;

    return (unsigned int)SJ_GetNumData(sj, SJ_LIN_FREE) >> 1;
}

unsigned int ADXPS2_GetNumDataSjiop(AdxtObj *adxt, int ch)
{
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_DATA) >> 1;
}

unsigned int ADXPS2_GetNumRoomSjiop(AdxtObj *adxt, int ch)
{
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_FREE) >> 1;
}

void ADXPS2_SendOutMode(int outmode)
{
    PS2RNA_SendOutMode(outmode);
}

void ADXPS2_StartAux(void)
{
    PS2RNA_StartAux();
}

void ADXPS2_StopAux(void)
{
    PS2RNA_StopAux();
}

void ADXPS2_SetAuxSw(AdxtObj *adxt, int sw)
{
    PS2RNA_SetAuxSw(adxt->rna, sw);
}

void ADXPS2_SetDualSw(AdxtObj *adxt, int sw)
{
    PS2RNA_SetDualSw(adxt->rna, sw);
}

void ADXPS2_GetDualSw(AdxtObj *adxt)
{
    PS2RNA_GetDualSw(adxt->rna);
}

void ADXPS2_OpenPort(unsigned int port)
{
    PS2RNA_OpenPort(port);
}

void ADXPS2_ClosePort(unsigned int port)
{
    PS2RNA_ClosePort(port);
}

int ADXPS2_IsPortOpen(unsigned int port)
{
    return PS2RNA_IsPortOpen(port);
}

void ADXRNA_Init(void)
{
    PS2RNA_Init();
}

void ADXRNA_Finish(void)
{
    PS2RNA_Finish();
}

void ADXRNA_EntryErrFunc(AdxErrFunc func, void *obj)
{
}

Ps2Rna *ADXRNA_Create(SjObj **sjo, int maxnch)
{
    return PS2RNA_Create(sjo, maxnch);
}

void ADXRNA_Destroy(Ps2Rna *rna)
{
    PS2RNA_SetPlaySw(rna, 0);
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_Destroy(rna);
}

void ADXRNA_Start(void)
{
    PS2RNA_Start();
}

void ADXRNA_Stop(Ps2Rna *rna)
{
    PS2RNA_Stop(rna);
}

void ADXRNA_SetTransSw(Ps2Rna *rna, int sw)
{
    PS2RNA_SetTransSw(rna, sw);
}

void ADXRNA_SetPlaySw(Ps2Rna *rna, int sw)
{
    PS2RNA_SetPlaySw(rna, sw);
}

void ADXRNA_GetTime(Ps2Rna *rna, int *ncount, int *tscale)
{
    PS2RNA_GetTime(rna, ncount, tscale);
}

int ADXRNA_GetNumData(Ps2Rna *rna)
{
    return PS2RNA_GetNumData(rna);
}

int ADXRNA_GetNumRoom(Ps2Rna *rna)
{
    return PS2RNA_GetNumRoom(rna);
}

void ADXRNA_GetStat(void)
{
    ADXMSG_PrintErr("ADXRNA_GetStat: not implemented\n");
    for (;;) {
    }
}

void ADXRNA_ExecServer(void)
{
    PS2RNA_ExecServer();
}

void ADXRNA_SetStartSmpl(void)
{
    PS2RNA_SetStartSmpl();
}

void ADXRNA_SetNumChan(Ps2Rna *rna, int nch)
{
    PS2RNA_SetNumChan(rna, nch);
}

void ADXRNA_SetSfreq(Ps2Rna *rna, int sfreq)
{
    PS2RNA_SetSfreq(rna, sfreq);
}

void ADXRNA_SetOutVol(Ps2Rna *rna, int vol)
{
    PS2RNA_SetOutVol(rna, vol);
}

void ADXRNA_SetOutPan(Ps2Rna *rna, int ch, int pan)
{
    PS2RNA_SetOutPan(rna, ch, pan);
}

void ADXRNA_SetOutBalance(Ps2Rna *rna, int balance)
{
    PS2RNA_SetOutBalance(rna, balance);
}

void ADXRNA_SetBitPerSmpl(Ps2Rna *rna, int bps)
{
    PS2RNA_SetBitPerSmpl(rna, bps);
}

int ADXRNA_GetSfreq(Ps2Rna *rna)
{
    return PS2RNA_GetSfreq(rna);
}

int ADXRNA_GetOutVol(Ps2Rna *rna)
{
    return PS2RNA_GetOutVol(rna);
}

int ADXRNA_GetOutPan(Ps2Rna *rna, int ch)
{
    return PS2RNA_GetOutPan(rna, ch);
}

int ADXRNA_GetOutBalance(Ps2Rna *rna)
{
    return PS2RNA_GetOutBalance(rna);
}

int ADXRNA_GetBitPerSmpl(void)
{
    return PS2RNA_GetBitPerSmpl();
}

int ADXRNA_DiscardData(Ps2Rna *rna, int nsmpl)
{
    return PS2RNA_DiscardData(rna, nsmpl);
}

void ADXRNA_ClearBuf(void)
{
}

void ADXRNA_SetPcmType(void)
{
}

void ADXRNA_SetOutMode(int mode)
{
    PS2RNA_SetOutMode(mode);
}

int ADXRNA_GetOutMode(void)
{
    return PS2RNA_GetOutMode();
}

void ADXRNA_SetTotalNumSmpl(Ps2Rna *rna, int nsmpl)
{
}

void ADXRNA_SetWavFname(void)
{
}

int ADXRNA_SetStmHdInfo(Ps2Rna *rna, char *info)
{
    PS2RNA_SetStmHdInfo(rna, info);
    return 0;
}
