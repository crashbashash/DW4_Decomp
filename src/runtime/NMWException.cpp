/* operator new, the catch-type match of the exception handler, the terminate and unexpected handlers, the chain of
 * static objects destroyed at exit and the static initializer run. */
#include "dw4/runtime/exception.h"
#include "dw4/runtime/cxxlib.h"


/* Allocates `size` bytes; while there is no memory it calls the new handler, and with no handler it throws
 * std::bad_alloc or returns null as __throws_bad_alloc says. */
void *operator new(size_t size) throw(std::bad_alloc) {
    void *block;

    if (size == 0) size = 1;
    while ((block = malloc(size)) == 0) {
        if (std::__new_handler) {
            std::__new_handler();
        } else if (std::__throws_bad_alloc) {
            throw std::bad_alloc();
        } else {
            return 0;
        }
    }
    return block;
}

/* Does a catch block for `catchtype` take an exception of `throwtype`? A type is written as a mangled name (P
 * pointer, R reference, C const, V volatile, v void). A class starts with '!' and a pointer to one with '*', and
 * lists itself and its bases, each name with the base's offset in the object, nothing for 0: "!Derived!!Base!8!".
 * The offset of the one that matches goes to *offset_result. */
extern "C" char __throw_catch_compare(const char *throwtype, const char *catchtype, long *offset_result) {
    const char *thrown, *caught;

    *offset_result = 0;
    /* catch (...) */
    if ((caught = catchtype) == 0) {
        return true;
    }
    thrown = throwtype;

    /* catch (void *), const or volatile or not, takes every pointer */
    if (*caught == 'P') {
        caught++;
        if (*caught == 'C') caught++;
        if (*caught == 'V') caught++;
        if (*caught == 'v') {
            if (*thrown == 'P' || *thrown == '*') {
                return true;
            }
        }
        caught = catchtype;
    }

    /* a class or a pointer to one: the catch block's class has to be among those the thrown one lists */
    switch (*thrown) {
    case '*':
    case '!':
        if (*thrown++ != *caught++) return false;
        for (;;) {
            if (*thrown == *caught++) {
                if (*thrown++ == '!') {
                    long offset;

                    /* the whole name matched: its offset follows */
                    for (offset = 0; *thrown != '!';) offset = offset * 10 + *thrown++ - '0';
                    *offset_result = offset;
                    return true;
                }
            } else {
                /* another name: past it and its offset, to the next one */
                while (*thrown++ != '!') ;
                while (*thrown++ != '!') ;
                if (*thrown == 0) return false;
                caught = catchtype + 1;
            }
        }
        return false;
    }

    /* pointers and references, level by level: the catch block may add const and volatile, not take them away */
    while ((*thrown == 'P' || *thrown == 'R') && *thrown == *caught) {
        thrown++;
        caught++;

        if (*caught == 'C') {
            if (*thrown == 'C') thrown++;
            caught++;
        }
        if (*thrown == 'C') return false;

        if (*caught == 'V') {
            if (*thrown == 'V') thrown++;
            caught++;
        }
        if (*thrown == 'V') return false;
    }

    /* the type itself has to be the same */
    for (; *thrown == *caught; thrown++, caught++) if (*thrown == 0) return true;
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
