#ifndef DW4_SONY_ASM_LINE_H
#define DW4_SONY_ASM_LINE_H

/* LINE makes one line of an __asm__ statement of its text, in which the names defined around it stand for registers. A
 * register may have several names, one for each thing it holds in turn. An instruction set two spaces in is in the delay
 * slot of the branch before it: it runs whether the branch is taken or not. */
#define LINE(text...) LINE_TEXT(text)
#define LINE_TEXT(text...) #text "\n"

#endif
