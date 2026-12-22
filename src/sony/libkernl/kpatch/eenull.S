/* The user-mode side of an alarm callback. srcfile's kernel code copies this to 0x82000 and returns from the
 * alarm interrupt into it in user mode, with the handler in $3 and its arguments in $4..$6: it runs the handler on
 * the stack below 0x82000 and goes back to the kernel through system call -8. */

	.set	noat
	.set	noreorder

#define SYSCALL_RETURN_FROM_USER_HANDLER -8
#define stack	$29
#define handler	$3

	.globl	UserModeDispatcher
	.ent	UserModeDispatcher
UserModeDispatcher:
	lui	stack, %hi(0x82000 - 64)
	jalr	handler
	addiu	stack, stack, %lo(0x82000 - 64)	/* delay slot */
	li	$3, SYSCALL_RETURN_FROM_USER_HANDLER
	syscall
	.end	UserModeDispatcher
	.p2align 4
