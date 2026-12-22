/* The kernel side of an alarm handler's trip through user mode. CallUserHandler keeps the interrupt's return
 * address and stack, puts the user-mode dispatcher in EPC and the handler and its arguments where the dispatcher
 * takes them ($3, then $4..$6), and returns from the exception into user mode. The dispatcher comes back through
 * system call 8, ReturnFromUserHandler, which drops back to kernel mode and returns to CallUserHandler's caller
 * on the kept stack. */

	.set	noat
	.set	noreorder

/* COP0 registers, and the bits of Status that count here */
#define Status		$12
#define EPC		$14	/* where eret goes */
#define SR_IE		0x1	/* interrupts on */
#define SR_EXL		0x2	/* in an exception, which means kernel mode */
#define SR_KSU		0x18	/* the mode otherwise */
#define SR_KSU_USER	0x10

	.bss
	.align	4
savedRa:
	.space	16
savedSp:
	.space	16

	.text
	.align	5

/* void CallUserHandler(void *dispatcher, AlarmHandler handler, int id, unsigned short target, void *arg) */
	.globl	CallUserHandler
	.ent	CallUserHandler
CallUserHandler:
	lui	$26, %hi(savedRa)
	sw	$31, %lo(savedRa)($26)
	lui	$26, %hi(savedSp)
	sw	$29, %lo(savedSp)($26)
	mtc0	$4, EPC
	sync.p
	move	$3, $5		/* the handler */
	move	$4, $6		/* its three arguments */
	move	$5, $7
	move	$6, $8
	/* user mode, with the exception level kept until ERET */
	mfc0	$26, Status
	ori	$26, $26, SR_KSU_USER | SR_EXL
	mtc0	$26, Status
	sync.p
	eret
	nop
	.end	CallUserHandler

/* void ReturnFromUserHandler(void) */
	.globl	ReturnFromUserHandler
	.ent	ReturnFromUserHandler
ReturnFromUserHandler:
	/* kernel mode, exception level and interrupts off */
	mfc0	$1, Status
	li	$26, ~(SR_KSU | SR_EXL | SR_IE)
	and	$1, $1, $26
	mtc0	$1, Status
	sync.p
	lui	$26, %hi(savedRa)
	lw	$31, %lo(savedRa)($26)
	lui	$26, %hi(savedSp)
	jr	$31
	lw	$29, %lo(savedSp)($26)	/* delay slot */
	.end	ReturnFromUserHandler
