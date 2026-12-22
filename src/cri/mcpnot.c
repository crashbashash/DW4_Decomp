/* CRI MCP: memory copies by the unit of 4, 8 or 32 bytes, "Sq" for the Dreamcast's store queues. On this machine all are memcpy. */
#include "dw4/cri/mcp.h"
#include <string.h>

void *MEM_Copy(void *dst, const void *src, int n)
{
    return memcpy(dst, src, n);
}

void MEM_Copy4(void *dst, void *src, int n)
{
    memcpy(dst, src, n);
}

void MEM_Copy8(void *dst, void *src, int n)
{
    memcpy(dst, src, n);
}

void MEM_Copy32(void *dst, void *src, int n)
{
    memcpy(dst, src, n);
}

/* The same four by way of the store queues, which this machine does not have: ordinary copies. Nothing calls them. */
void MEM_CopySq(void *dst, void *src, int n)
{
    MEM_Copy(dst, src, n);
}

void MEM_CopySq4(void *dst, void *src, int n)
{
    MEM_Copy4(dst, src, n);
}

void MEM_CopySq8(void *dst, void *src, int n)
{
    MEM_Copy8(dst, src, n);
}

void MEM_CopySq32(void *dst, void *src, int n)
{
    MEM_Copy32(dst, src, n);
}
