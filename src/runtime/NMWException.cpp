/* operator new, the catch-type match of the exception handler, the terminate and unexpected handlers, the chain of
 * static objects destroyed at exit and the static initializer run. */
#include "dw4/runtime/exception.h"
#include "dw4/runtime/cxxlib.h"


/* Allocates `size` bytes; while there is no memory it calls the new handler, and with no handler it throws
 * std::bad_alloc or returns null as __throws_bad_alloc says. */
void *operator new(size_t size) throw(std::bad_alloc) {
    void *ptr;

    if (size == 0) size = 1;
    while ((ptr = malloc(size)) == 0) {
        if (std::__new_handler) {
            std::__new_handler();
        } else if (std::__throws_bad_alloc) {
            throw std::bad_alloc();
        } else {
            return 0;
        }
    }
    return ptr;
}

/* Does a catch block for `catchtype` take an exception of `throwtype`? A type is written as a mangled name (P
 * pointer, R reference, C const, V volatile, v void). A class starts with '!' and a pointer to one with '*', and
 * lists itself and its bases, each name with the base's offset in the object, nothing for 0: "!Derived!!Base!8!".
 * The offset of the one that matches goes to *offset_result. */
extern "C" char __throw_catch_compare(const char *throwtype, const char *catchtype, long *offset_result) {
    const char *cptr1, *cptr2;

    *offset_result = 0;
    /* catch (...) */
    if ((cptr2 = catchtype) == 0) {
        return true;
    }
    cptr1 = throwtype;

    /* catch (void *), const or volatile or not, takes every pointer */
    if (*cptr2 == 'P') {
        cptr2++;
        if (*cptr2 == 'C') cptr2++;
        if (*cptr2 == 'V') cptr2++;
        if (*cptr2 == 'v') {
            if (*cptr1 == 'P' || *cptr1 == '*') {
                return true;
            }
        }
        cptr2 = catchtype;
    }

    /* a class or a pointer to one: the catch block's class has to be among those the thrown one lists */
    switch (*cptr1) {
    case '*':
    case '!':
        if (*cptr1++ != *cptr2++) return false;
        for (;;) {
            if (*cptr1 == *cptr2++) {
                if (*cptr1++ == '!') {
                    long offset;

                    /* the whole name matched: its offset follows */
                    for (offset = 0; *cptr1 != '!';) offset = offset * 10 + *cptr1++ - '0';
                    *offset_result = offset;
                    return true;
                }
            } else {
                /* another name: past it and its offset, to the next one */
                while (*cptr1++ != '!') ;
                while (*cptr1++ != '!') ;
                if (*cptr1 == 0) return false;
                cptr2 = catchtype + 1;
            }
        }
        return false;
    }

    /* pointers and references, level by level: the catch block may add const and volatile, not take them away */
    while ((*cptr1 == 'P' || *cptr1 == 'R') && *cptr1 == *cptr2) {
        cptr1++;
        cptr2++;

        if (*cptr2 == 'C') {
            if (*cptr1 == 'C') cptr1++;
            cptr2++;
        }
        if (*cptr1 == 'C') return false;

        if (*cptr2 == 'V') {
            if (*cptr1 == 'V') cptr1++;
            cptr2++;
        }
        if (*cptr1 == 'V') return false;
    }

    /* the type itself has to be the same */
    for (; *cptr1 == *cptr2; cptr1++, cptr2++) if (*cptr1 == 0) return true;
    return false;
}

static void default_unexpected_handler();
static void default_terminate_handler();

static std::terminate_handler thandler = default_terminate_handler;
static std::unexpected_handler uhandler = default_unexpected_handler;

/* A function's exception specification was violated. */
extern "C" void __call_unexpected_handler(void) {
    uhandler();
}

extern "C" void __terminate(void) {
    thandler();
}

static void default_unexpected_handler() {
    thandler();
}

static void default_terminate_handler() {
    abort();
}

/* A static object with a destructor, registered when its constructor has run; the chain runs newest first at exit. */
typedef struct DestructorChain {
    struct DestructorChain *next;
    void (*destructor)(void *object, short flag);
    void *object;
} DestructorChain;

static DestructorChain *__global_destructor_chain;

extern "C" void __destroy_global_chain(void) {
    DestructorChain *link;

    while ((link = __global_destructor_chain) != 0) {
        __global_destructor_chain = link->next;
        link->destructor(link->object, -1);
    }
}

extern "C" void *__register_global_object(void *object, void (*destructor)(void *object, short flag), DestructorChain *link) {
    link->next = __global_destructor_chain;
    link->destructor = destructor;
    link->object = object;
    __global_destructor_chain = link;
    return object;
}

/* Runs the static initializers of the image; the exception index bounds it is also given are found by
 * __GetExceptionIndexBounds instead. */
extern "C" void __call_static_initializers(StaticInitializer *begin, StaticInitializer *end, ExceptionTableIndex *extab_begin, ExceptionTableIndex *extab_end) {
    StaticInitializer *initializer;

    for (initializer = begin; initializer < end; initializer++) {
        (*initializer)();
    }
}
