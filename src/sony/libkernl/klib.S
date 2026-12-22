/* klib.S - the kernel's calls, one function each (libkernl.a klib.o). A C program calls them with the arguments in $4
 * and on; the kernel leaves its answer in $2. A negative number is the form for an interrupt handler, whose name begins
 * with i. An underscore stands where libkernl has a function of its own around the call. RFU: reserved for future use. */

	.set	noreorder

	.text
	.align	6

#define SYSCALL(name, number) \
	.globl name; \
	.ent name; \
	name: li $3, number; \
	syscall; \
	jr $31; \
	nop; /* the delay slot */ \
	.end name

/* the machine */
SYSCALL(RFU000_FullReset, 0)
SYSCALL(ResetEE, 1)
SYSCALL(SetGsCrt, 2)
SYSCALL(RFU003, 3)
SYSCALL(_Exit, 4)
SYSCALL(RFU005, 5)
SYSCALL(_LoadExecPS2, 6)
SYSCALL(_ExecPS2, 7)
SYSCALL(RFU008, 8)
SYSCALL(RFU009, 9)

/* interrupts and exceptions */
SYSCALL(AddSbusIntcHandler, 10)
SYSCALL(RemoveSbusIntcHandler, 11)
SYSCALL(Interrupt2Iop, 12)
SYSCALL(SetVTLBRefillHandler, 13)
SYSCALL(SetVCommonHandler, 14)
SYSCALL(SetVInterruptHandler, 15)
SYSCALL(AddIntcHandler, 16)
SYSCALL(AddIntcHandler2, 16)
SYSCALL(RemoveIntcHandler, 17)
SYSCALL(AddDmacHandler, 18)
SYSCALL(AddDmacHandler2, 18)
SYSCALL(RemoveDmacHandler, 19)
SYSCALL(_EnableIntc, 20)
SYSCALL(_DisableIntc, 21)
SYSCALL(_EnableDmac, 22)
SYSCALL(_DisableDmac, 23)
SYSCALL(SetAlarm, 252)
SYSCALL(ReleaseAlarm, 253)
SYSCALL(_iEnableIntc, -26)
SYSCALL(_iDisableIntc, -27)
SYSCALL(_iEnableDmac, -28)
SYSCALL(_iDisableDmac, -29)
SYSCALL(iSetAlarm, -254)
SYSCALL(iReleaseAlarm, -255)

/* threads */
SYSCALL(CreateThread, 32)
SYSCALL(DeleteThread, 33)
SYSCALL(_StartThread, 34)
SYSCALL(ExitThread, 35)
SYSCALL(ExitDeleteThread, 36)
SYSCALL(TerminateThread, 37)
SYSCALL(iTerminateThread, -38)
SYSCALL(DisableDispatchThread, 39)
SYSCALL(EnableDispatchThread, 40)
SYSCALL(ChangeThreadPriority, 41)
SYSCALL(iChangeThreadPriority, -42)
SYSCALL(RotateThreadReadyQueue, 43)
SYSCALL(_iRotateThreadReadyQueue, -44)
SYSCALL(ReleaseWaitThread, 45)
SYSCALL(iReleaseWaitThread, -46)
SYSCALL(GetThreadId, 47)
SYSCALL(ReferThreadStatus, 48)
SYSCALL(iReferThreadStatus, -49)
SYSCALL(SleepThread, 50)
SYSCALL(WakeupThread, 51)
SYSCALL(_iWakeupThread, -52)
SYSCALL(CancelWakeupThread, 53)
SYSCALL(iCancelWakeupThread, -54)
SYSCALL(SuspendThread, 55)
SYSCALL(_iSuspendThread, -56)
SYSCALL(ResumeThread, 57)
SYSCALL(iResumeThread, -58)
SYSCALL(JoinThread, 59)
SYSCALL(RFU060, 60)
SYSCALL(RFU061, 61)
SYSCALL(EndOfHeap, 62)
SYSCALL(RFU063, 63)

/* semaphores */
SYSCALL(CreateSema, 64)
SYSCALL(DeleteSema, 65)
SYSCALL(SignalSema, 66)
SYSCALL(iSignalSema, -67)
SYSCALL(WaitSema, 68)
SYSCALL(PollSema, 69)
SYSCALL(iPollSema, -70)
SYSCALL(ReferSemaStatus, 71)
SYSCALL(iReferSemaStatus, -72)
SYSCALL(RFU073, 73)

/* the console's settings, the GS's vertical and horizontal parameters */
SYSCALL(SetOsdConfigParam, 74)
SYSCALL(GetOsdConfigParam, 75)
SYSCALL(GetGsHParam, 76)
SYSCALL(GetGsVParam, 77)
SYSCALL(SetGsHParam, 78)
SYSCALL(SetGsVParam, 79)

/* event flags: reserved. The library's kernel patches take the numbers from 84 to 91 for calls of their own */
SYSCALL(RFU080_CreateEventFlag, 80)
SYSCALL(RFU081_DeleteEventFlag, 81)
SYSCALL(RFU082_SetEventFlag, 82)
SYSCALL(RFU083_iSetEventFlag, -83)
SYSCALL(RFU084_ClearEventFlag, 84)
SYSCALL(RFU085_iClearEventFlag, -85)
SYSCALL(RFU086_WaitEvnetFlag, 86)
SYSCALL(RFU087_PollEvnetFlag, 87)
SYSCALL(RFU088_iPollEvnetFlag, -88)
SYSCALL(RFU089_ReferEventFlagStatus, 89)
SYSCALL(RFU090_iReferEventFlagStatus, -90)
SYSCALL(RFU091, 91)

/* single interrupt handlers on and off */
SYSCALL(EnableIntcHandler, 92)
SYSCALL(iEnableIntcHandler, -92)
SYSCALL(DisableIntcHandler, 93)
SYSCALL(iDisableIntcHandler, -93)
SYSCALL(EnableDmacHandler, 94)
SYSCALL(iEnableDmacHandler, -94)
SYSCALL(DisableDmacHandler, 95)
SYSCALL(iDisableDmacHandler, -95)

/* the processor: segments, caches, COP0 */
SYSCALL(KSeg0, 96)
SYSCALL(EnableCache, 97)
SYSCALL(DisableCache, 98)
SYSCALL(GetCop0, 99)
SYSCALL(FlushCache, 100)
SYSCALL(CpuConfig, 102)
SYSCALL(iGetCop0, -103)
SYSCALL(iFlushCache, -104)
SYSCALL(iCpuConfig, -106)

/* the link to the I/O processor, timers, settings, the GS's interrupts */
SYSCALL(sceSifStopDma, 107)
SYSCALL(SetCPUTimerHandler, 108)
SYSCALL(SetCPUTimer, 109)
SYSCALL(SetOsdConfigParam2, 110)
SYSCALL(GetOsdConfigParam2, 111)
SYSCALL(GsGetIMR, 112)
SYSCALL(iGsGetIMR, -112)
SYSCALL(GsPutIMR, 113)
SYSCALL(iGsPutIMR, -113)
SYSCALL(SetPgifHandler, 114)
SYSCALL(SetVSyncFlag, 115)
SYSCALL(RFU116, 116)
SYSCALL(_print, 117)
SYSCALL(sceSifDmaStat, 118)
SYSCALL(isceSifDmaStat, -118)
SYSCALL(sceSifSetDma, 119)
SYSCALL(isceSifSetDma, -119)
SYSCALL(sceSifSetDChain, 120)
SYSCALL(isceSifSetDChain, -120)
SYSCALL(sceSifSetReg, 121)
SYSCALL(sceSifGetReg, 122)
SYSCALL(_ExecOSD, 123)
SYSCALL(Deci2Call, 124)
SYSCALL(PSMode, 125)
SYSCALL(MachineType, 126)
SYSCALL(GetMemorySize, 127)
SYSCALL(_InitTLB, 130)
