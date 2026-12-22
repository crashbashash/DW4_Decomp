#ifndef DW4_IGMEMORYPOOLTYPE_H
#define DW4_IGMEMORYPOOLTYPE_H

/* The memory pool's type, for the headers that only pass a pool along. */
#ifdef __cplusplus
namespace Gap { namespace Core { class igMemoryPool; } }
typedef Gap::Core::igMemoryPool igMemoryPoolView;
#else
typedef struct igMemoryPoolView igMemoryPoolView;
#endif

#endif
