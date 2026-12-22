/* tlbtrap.S - the EE's kernel-mode exception entries (libkernl.a tlbtrap.o). tlbfunc.c installs _kTLBException for the
 * TLB exceptions and _kDebugException for whatever SetDebugHandler is asked to catch. Each saves every register to the
 * exception frame and then returns from the exception into its own second half, which runs the handler the program
 * registered on the handler stack. The TLB path goes back to the interrupted program through system call 84,
 * _kExitTLBHandler; the debug path ends in a BREAK. */

	.set	noat
	.set	noreorder

#define frame		$26
#define stack		$29

/* COP0 registers */
#define BadVAddr	$8	/* the address that failed */
#define Status		$12
#define Cause		$13	/* bits 2 to 6: the exception's number */
#define EPC		$14	/* where eret goes */
#define BadPAddr	$23

/* Status: interrupts on, the exception level, and user mode */
#define SR_IE		0x1
#define SR_EXL		0x2
#define SR_KSU		0x18
#define SR_KSU_USER	0x10

/* what the program registered (tlbfunc.c) is called with these */
#define argStatus	$4
#define argCause	$5
#define argEpc		$6
#define argBadVAddr	$7

/* system call _kExitTLBHandler, in the form for interrupt handlers */
#define SYSCALL_EXIT_TLB_HANDLER -84

/* the general registers but $26 and $27, which belong to the kernel; $2 and $1 are free once they are saved */
#define SAVE_GENERAL \
	sq $1, 0x10(frame); sq $2, 0x20(frame); sq $3, 0x30(frame); sq $4, 0x40(frame); \
	sq $5, 0x50(frame); sq $6, 0x60(frame); sq $7, 0x70(frame); sq $8, 0x80(frame); \
	sq $9, 0x90(frame); sq $10, 0xa0(frame); sq $11, 0xb0(frame); sq $12, 0xc0(frame); \
	sq $13, 0xd0(frame); sq $14, 0xe0(frame); sq $15, 0xf0(frame); sq $16, 0x100(frame); \
	sq $17, 0x110(frame); sq $18, 0x120(frame); sq $19, 0x130(frame); sq $20, 0x140(frame); \
	sq $21, 0x150(frame); sq $22, 0x160(frame); sq $23, 0x170(frame); sq $24, 0x180(frame); \
	sq $25, 0x190(frame); sq $28, 0x1c0(frame); sq $29, 0x1d0(frame); sq $30, 0x1e0(frame); \
	sq $31, 0x1f0(frame)
#define RESTORE_GENERAL \
	lq $1, 0x10(frame); lq $2, 0x20(frame); lq $3, 0x30(frame); lq $4, 0x40(frame); \
	lq $5, 0x50(frame); lq $6, 0x60(frame); lq $7, 0x70(frame); lq $8, 0x80(frame); \
	lq $9, 0x90(frame); lq $10, 0xa0(frame); lq $11, 0xb0(frame); lq $12, 0xc0(frame); \
	lq $13, 0xd0(frame); lq $14, 0xe0(frame); lq $15, 0xf0(frame); lq $16, 0x100(frame); \
	lq $17, 0x110(frame); lq $18, 0x120(frame); lq $19, 0x130(frame); lq $20, 0x140(frame); \
	lq $21, 0x150(frame); lq $22, 0x160(frame); lq $23, 0x170(frame); lq $24, 0x180(frame); \
	lq $25, 0x190(frame); lq $28, 0x1c0(frame); lq $29, 0x1d0(frame); lq $30, 0x1e0(frame); \
	lq $31, 0x1f0(frame)
/* the other registers of the integer unit */
#define SAVE_SPECIAL \
	mfhi $2; lui $1, %hi(EERH0); sd $2, %lo(EERH0)($1); \
	mfhi1 $2; lui $1, %hi(EERH1); sd $2, %lo(EERH1)($1); \
	mflo $2; lui $1, %hi(EERL0); sd $2, %lo(EERL0)($1); \
	mflo1 $2; lui $1, %hi(EERL1); sd $2, %lo(EERL1)($1); \
	mfsa $2; lui $1, %hi(EERSA); sd $2, %lo(EERSA)($1)
#define RESTORE_SPECIAL \
	lui $2, %hi(EERH0); ld $2, %lo(EERH0)($2); mthi $2; \
	lui $2, %hi(EERH1); ld $2, %lo(EERH1)($2); mthi1 $2; \
	lui $2, %hi(EERL0); ld $2, %lo(EERL0)($2); mtlo $2; \
	lui $2, %hi(EERL1); ld $2, %lo(EERL1)($2); mtlo1 $2; \
	lui $2, %hi(EERSA); ld $2, %lo(EERSA)($2); mtsa $2

/* void _kTLBException(void): calls handler(status, cause, epc, badVAddr, frame) */
	.globl	_kTLBException
	.align	6
	.ent	_kTLBException
_kTLBException:
	lui	frame, %hi(EEREG)
	addiu	frame, frame, %lo(EEREG)
	SAVE_GENERAL
	SAVE_SPECIAL
	mfc0	argStatus, Status
	mfc0	argCause, Cause
	mfc0	argEpc, EPC
	mfc0	argBadVAddr, BadVAddr
	lui	$8, %hi(EEREG)			/* the fifth argument */
	addiu	$8, $8, %lo(EEREG)
	lui	$1, %hi(EEEPC)
	sw	argEpc, %lo(EEEPC)($1)
	lui	$1, %hi(.L_kTLBLaunch)
	addiu	$1, $1, %lo(.L_kTLBLaunch)
	mtc0	$1, EPC
	sync.p
	mfc0	$1, Status			/* go on with interrupts off */
	li	$2, ~SR_IE
	and	$1, $1, $2
	mtc0	$1, Status
	sync.p
	eret
.L_kTLBLaunch:
	lui	$1, %hi(_kTLBRefillHandler)
	lw	$1, %lo(_kTLBRefillHandler)($1)
	lui	stack, %hi(EEREG)		/* the stack ends where the frame begins */
	jalr	$1
	addiu	stack, stack, %lo(EEREG)	/* delay slot */
	li	$3, SYSCALL_EXIT_TLB_HANDLER
	syscall
	.end	_kTLBException

/* void _kExitTLBHandler(void): back to the interrupted program with all its registers */
	.globl	_kExitTLBHandler
	.align	6
	.ent	_kExitTLBHandler
_kExitTLBHandler:
	mfc0	$1, Status			/* kernel mode, no exception level, interrupts off */
	li	$26, ~(SR_KSU | SR_EXL | SR_IE)
	and	$1, $1, $26
	mtc0	$1, Status
	sync.p
	lui	$2, %hi(EEEPC)
	lw	$2, %lo(EEEPC)($2)
	mtc0	$2, EPC
	sync.p
	RESTORE_SPECIAL
	sync.p
	lui	frame, %hi(EEREG)
	addiu	frame, frame, %lo(EEREG)
	RESTORE_GENERAL
	mfc0	$26, Status			/* after eret: user mode, interrupts on */
	ori	$26, $26, SR_KSU_USER | SR_EXL | SR_IE
	mtc0	$26, Status
	sync.p
	eret
	.end	_kExitTLBHandler

/* void _kDebugException(void): calls handler(status, cause, epc, badVAddr, badPAddr, frame) */
	.globl	_kDebugException
	.align	6
	.ent	_kDebugException
_kDebugException:
	lui	frame, %hi(EEREG)
	addiu	frame, frame, %lo(EEREG)
	SAVE_GENERAL
	SAVE_SPECIAL
	mfc0	argStatus, Status
	mfc0	argCause, Cause
	mfc0	argEpc, EPC
	mfc0	argBadVAddr, BadVAddr
	mfc0	$8, BadPAddr			/* the fifth argument */
	lui	$9, %hi(EEREG)			/* the sixth */
	addiu	$9, $9, %lo(EEREG)
	lui	$1, %hi(.L_kDebugLaunch)
	addiu	$1, $1, %lo(.L_kDebugLaunch)
	mtc0	$1, EPC
	sync.p
	mfc0	$1, Status			/* go on with interrupts off */
	li	$2, ~SR_IE
	and	$1, $1, $2
	mtc0	$1, Status
	sync.p
	eret
.L_kDebugLaunch:
	andi	$2, argCause, 0x7c		/* the exception's number, times 4 */
	lui	$1, %hi(_kDebugHandler)
	addu	$1, $1, $2
	lw	$1, %lo(_kDebugHandler)($1)
	lui	stack, %hi(EEREG)
	jalr	$1
	addiu	stack, stack, %lo(EEREG)	/* delay slot */
	break	0x3ff, 0x3ff
	nop
	.end	_kDebugException

/* The handler stack, 0x1000 bytes that grow down from the frame, and the frame: the general registers at 16 bytes
 * each, then HI, HI1, LO, LO1, SA and the saved EPC. */
	.bss
	.align	6
	.space	0x1000
EEREG:
	.space	0x200
EERH0:
	.space	8
EERH1:
	.space	8
EERL0:
	.space	8
EERL1:
	.space	8
EERSA:
	.space	8
EEEPC:
	.space	8
