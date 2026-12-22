/* The program as the original's linker laid it out: one piece at 0x100000, each section behind the last one at its own
 * alignment. No function or variable has an address here. The lists in between are written by tools/gamelink.py from
 * link-order.tsv; docs/changing-the-game.md says how a new file gets into them. */
ENTRY(_start)

/* the main thread: its stack ends where the memory for programs does, and the heap takes the rest above the program */
_stack = 0x01f00000;
_stack_size = 0x00100000;
_heap_size = 0xffffffff;

/* the processor's fast memory */
__fast_memory_start__ = 0x70000000;
__fast_memory_size__ = 0x00004000;

PHDRS { program PT_LOAD FLAGS(7); }

SECTIONS
{
    __code_start__ = 0x00100000;
    .text __code_start__ : { INCLUDE text.ld } :program
    /* the programs for the vector unit */
    .vutext : ALIGN(128) { INCLUDE vutext.ld }

    .data : ALIGN(128) { __data_start__ = .; INCLUDE data.ld }
    __code_size__ = __data_start__ - __code_start__;
    .rodata : ALIGN(128) { INCLUDE rodata.ld }

    /* the functions that build the global objects, and the table of them */
    .init : ALIGN(128) { INCLUDE init.ld }
    .ctor : ALIGN(64)
    {
        __ctors_start__ = .;
        INCLUDE ctor.ld
        . = ALIGN(64);
        __ctors_end__ = .;
    }
    .vtables : ALIGN(128) { INCLUDE vtables.ld }

    /* what to do with an exception, and the index to it by function */
    .exception : ALIGN(16) { INCLUDE exception.ld }
    .exceptix : ALIGN(16)
    {
        __exception_table_start__ = .;
        INCLUDE exceptix.ld
        __exception_table_end__ = .;
        . = ALIGN(16);
        LONG(__code_start__)
        __initialized_data_end__ = .;
    }
    __initialized_data_size__ = __initialized_data_end__ - __data_start__;

    /* what the code reads through gp, 64 KB at most: the float and double constants and the smallest variables */
    _gp = ALIGN(__initialized_data_end__, 16) + 0x8000;
    .literals : ALIGN(128)
    {
        INCLUDE literals.ld
        __small_data_start__ = .;
    }
    .sdata : ALIGN(128) { INCLUDE sdata.ld }

    /* what starts at zero is not in the file */
    .sbss : ALIGN(128)
    {
        _fbss = .;
        INCLUDE sbss.ld
        __uninitialized_data_start__ = .;
    }
    __small_data_size__ = __uninitialized_data_start__ - __small_data_start__;
    .bss : ALIGN(128)
    {
        INCLUDE bss.ld
        INCLUDE common.ld
        . = ALIGN(128);
        _end = .;
    }
    __uninitialized_data_size__ = _end - __uninitialized_data_start__;

    /DISCARD/ : { *(*) }
}
