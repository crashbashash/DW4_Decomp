#ifndef DW4_IGARENACHUNK_H
#define DW4_IGARENACHUNK_H

#include "src/engine/core/igMemoryPoolMacros.h"

/* The kit's name of the type (igCore/igTypes.h). */
typedef unsigned int igUnsignedInt;

/* The blocks of igArenaMemoryPool and igMallocMemoryPool. The arena is Doug Lea's malloc 2.7.2 of 17 August 2002, which is in
 * the public domain (gee.cs.oswego.edu/pub/misc/malloc-2.7.2.c), adapted by the engine's authors: igArenaState is
 * its malloc_state, igArenaChunk stands for its malloc_chunk, and what works on them keeps the names of its macros.
 * Unlike there, a chunk's header is one word, or three (`extended`) when the payload has 512 KB or more, the pool's
 * index does not fit five bits, or the chunk did not come from the arena. The memory follows the header at once, so
 * the last header byte is the one before it, and its top bit tells the two forms apart there too. */
/* What the one-word header holds: 19 bits of the payload's size, and 5 bits of half the pool's index. */
#define SHORT_SIZE_BITS 19
#define SHORT_SIZE_LIMIT (1 << SHORT_SIZE_BITS)
#define SHORT_POOL_BITS 5
#define SHORT_POOL_LIMIT (1 << SHORT_POOL_BITS)
/* The two headers in bytes. */
#define SHORT_HEADER_BYTES 4
#define LONG_HEADER_BYTES 12
/* The kit's class (igCore/igArenaMemoryPool.h, which only declares it; igMemoryPool.h's block check calls its two
 * functions). */
struct igArenaChunk {
    unsigned char prevInUse : 1;    /* the chunk before this one is in use: dlmalloc's PREV_INUSE */
    unsigned char words : 4;        /* the chunk's bytes beside the rounded payload, in words, less one */
    unsigned size : 19;
    unsigned char poolLow : 5;
    unsigned char gangMember : 1;   /* one of a gang allocation: a GangRecord is before it */
    unsigned char aligned : 1;      /* igMallocMemoryPool moved it up in its block; the offset is in the two bytes before */
    unsigned char extended : 1;     /* the header has the next two words */
    int unused0;
    unsigned short sizeHigh : 12;
    unsigned poolHigh : 12;
    unsigned char mapped : 1;       /* dlmalloc's IS_MMAPPED */
    unsigned char external : 1;     /* taken from the system's allocator, not from the arena */
    unsigned char unused : 5;
    unsigned char tailExtended : 1; /* `extended` again, in the byte before the memory */

    /* The size of the memory, as it was asked for. */
    unsigned int getSize() {
        if (extended == 0) {
            return size;
        }
        return size + (sizeHigh << SHORT_SIZE_BITS);
    }
    /* The index of the pool that owns the chunk. */
    int getMemoryPoolIndex() {
        if (extended == 0) {
            return poolLow * 2;
        }
        return (poolLow + (poolHigh << 5)) * 2;
    }
};
/* dlmalloc's sizes: the bins, those that hold one size each (below MIN_LARGE_SIZE), and the fast bins, which hold
 * small free chunks without joining them until one of FASTBIN_CONSOLIDATION_THRESHOLD bytes comes about. */
#define SIZE_SZ 4
#define NBINS 96
#define NFASTBINS 10
#define SMALLBIN_WIDTH 8
#define MIN_LARGE_SIZE 256
#define FASTBIN_CONSOLIDATION_THRESHOLD (DEFAULT_TRIM_THRESHOLD >> 1)
/* The largest payload a fast bin may take, and the largest it takes unless told otherwise. */
#define MAX_FAST_SIZE 80
#define DEFAULT_MXFAST 64
#define DEFAULT_TRIM_THRESHOLD (256 * 1024)
#define DEFAULT_MMAP_THRESHOLD (256 * 1024)
#define DEFAULT_TOP_PAD 0
#define DEFAULT_MMAP_MAX 0
#define MALLOC_ALIGNMENT 8
#define MALLOC_ALIGN_MASK (MALLOC_ALIGNMENT - 1)
#define fastbin_index(sz) (((sz) >> 3) - 2)
#define in_smallbin_range(sz) ((sz) < MIN_LARGE_SIZE)
#define smallbin_index(sz) ((sz) >> 3)
/* The map of bins that may hold a chunk, a bit a bin. */
#define BINMAPSHIFT 5
#define BITSPERMAP (1 << BINMAPSHIFT)
#define BINMAPSIZE (NBINS / BITSPERMAP)
#define idx2block(i) ((i) >> BINMAPSHIFT)
#define idx2bit(i) (1 << ((i) & (BITSPERMAP - 1)))
#define mark_bin(state, i) ((state)->binmap[idx2block(i)] |= idx2bit(i))
#define get_binmap(state, i) ((state)->binmap[idx2block(i)] & idx2bit(i))
/* A request that would wrap around zero once it is rounded up. */
#define REQUEST_OUT_OF_RANGE(req) ((req) >= (unsigned int)-32)
/* A bin of the arena: a chunk header that only anchors a free list, with room after it for the two
 * links in either header form. */
struct ArenaBin {
    igArenaChunk header;
    int linkRoom[2];
};
/* dlmalloc's malloc_state. The low two bits of max_fast are its ANYCHUNKS_BIT and FASTCHUNKS_BIT. The words from
 * `blocks` to `rawMemory`, and the last three, are the arena's own: the bounds of each stretch of system memory it took
 * (two entries a block), the memory it was given instead, and the range its blocks lie in. */
struct igArenaState {
    unsigned int max_fast;
    igArenaChunk *fastbins[NFASTBINS];
    igArenaChunk *top;
    igArenaChunk *last_remainder;
    ArenaBin bins[NBINS];
    unsigned int binmap[BINMAPSIZE + 1]; /* the word past the bins is always 0 */
    unsigned int trim_threshold;
    int top_pad;
    unsigned int mmap_threshold;
    int n_mmaps;
    int n_mmaps_max;
    int max_n_mmaps;
    unsigned int pagesize;
    int morecore_properties;
    igArenaChunk **blocks;
    int blockCapacity;
    int blockCount;
    int maxBlockPairs;
    void *rawMemory;
    int mmapped_mem;
    int sbrked_mem;
    int max_sbrked_mem;
    int max_mmapped_mem;
    int systemBytes;
    char *lowestAddress;
    char *highestAddress;
};
/* The bytes that the memory of chunk `h` takes: the size in its header, whose upper bits are in the third word of the long
 * form, rounded up to a word. The header is not counted. */
static inline unsigned int alignedPayloadSize(igArenaChunk *h) {
    unsigned int size = h->size;
    if (h->extended == 1) {
        size += h->sizeHigh << SHORT_SIZE_BITS;
    }
    size = (size + 3) & ~3;
    return size;
}
/* Chunk size in bytes: the 19-bit size (12 more bits in the third word when extended), rounded to a word, plus the
 * header words. */
static inline unsigned int chunksize(igArenaChunk *h) {
    unsigned int size = h->size;
    if (h->extended == 1) {
        size += h->sizeHigh << SHORT_SIZE_BITS;
    }
    size = (size + 3) & ~3;
    return size + (h->words + 1) * 4;
}
/* The chunk `offset` bytes from `h` (dlmalloc's chunk_at_offset). */
#define chunk_at_offset(h, offset) ((igArenaChunk *)((char *)(h) + (offset)))
/* dlmalloc's inuse: the chunk after `h` says whether `h` is in use. */
#define inuse(h) (chunk_at_offset(h, chunksize(h))->prevInUse)
/* The byte before a chunk's memory: the last of its header in either form. */
struct ChunkTail {
    unsigned char low : 7;
    unsigned char extended : 1;
};
/* A free chunk's list links follow its header: after one word in the short form, after three in the
 * 12-byte form. */
struct ChunkLinks {
    igArenaChunk *fd;
    igArenaChunk *bk;
};
static inline ChunkLinks *chunkLinks(igArenaChunk *h) {
    return (ChunkLinks *)((char *)h + (h->extended == 0 ? SHORT_HEADER_BYTES : LONG_HEADER_BYTES));
}
/* The bytes of a chunk's header, before its memory. */
static inline int chunkHeaderBytes(igArenaChunk *h) {
    return h->extended == 0 ? SHORT_HEADER_BYTES : LONG_HEADER_BYTES;
}
/* dlmalloc's largebin_index: the bin of a chunk outside the small bins. The large bins come four to each power of two:
 * the power gives the group, the two bits of the size below its highest one the bin in the group. The bit's number is
 * found by halves, without a branch (the public-domain source's own "finding the ceiling of the log base 2"): `x` is the
 * size in units of 256, each step moves it up by `m` and counts that into `n` when the upper bits are empty. All sizes
 * from 16 MB on share the last bin. */
static inline unsigned int largebin_index(unsigned int size) {
    unsigned int x = size >> 8;
    unsigned int m;
    if (x >= 0x10000) {
        return NBINS - 1;
    }
    {
        unsigned int n = ((x - 0x100) >> 16) & 8;
        x <<= n;
        m = ((x - 0x1000) >> 16) & 4;
        n += m;
        x <<= m;
        m = ((x - 0x4000) >> 16) & 2;
        n += m;
        /* The highest bit of `x` is bit 14 or 15 now, so that the shift leaves 1, or else 2 or 3, of which the last term
         * makes 1 or 2. Less the moves, counted in `n`, that is the number the bit had at first. */
        x = (x << m) >> 14;
        m = 13 - n + (x & ~(x >> 1));
    }
    /* The two bits of `size` below its highest one, which is bit m + 8. */
    return MIN_LARGE_SIZE / SMALLBIN_WIDTH + (m << 2) + ((size >> (m + 6)) & 3);
}
/* Whether the system mapped a chunk on its own (dlmalloc's IS_MMAPPED), which only the 12-byte
 * header can say. */
static inline int chunk_is_mmapped(igArenaChunk *h) {
    if (h->extended == 1) {
        return h->mapped;
    }
    return 0;
}
/* Whether a chunk was taken straight from the system allocator instead of the arena, which only the
 * 12-byte header can say. */
static inline int chunkIsExternal(igArenaChunk *h) {
    if (h->extended == 1) {
        return h->external;
    }
    return 0;
}
/* dlmalloc's prev_inuse. */
static inline int prev_inuse(igArenaChunk *h) {
    return h->prevInUse;
}
/* The memory a chunk hands out, after its header (dlmalloc's chunk2mem). */
static inline char *chunk2mem(igArenaChunk *h) {
    return (char *)h + (h->extended == 0 ? SHORT_HEADER_BYTES : LONG_HEADER_BYTES);
}
/* What stands around a block's memory when the pool uses sentinels: before it the distance back to the chunk's own
 * memory and a mark, and a mark in the chunk's last word. */
#define HEAD_SENTINEL 0xAAAAAAAF
#define TAIL_SENTINEL 0xBBBBBBBF
struct SentinelHead {
    unsigned int offset;
    unsigned int mark;
};
/* The largest offset taken for real: a larger one means that the mark before the memory is there by chance or broken. */
#define MAX_SENTINEL_OFFSET 0x100010
/* What the sentinels of a gang member take: the head and the mark in the last word. */
#define GANG_SENTINEL_BYTES (sizeof(SentinelHead) + sizeof(unsigned int))
static inline unsigned int *tailSentinel(igArenaChunk *h) {
    return (unsigned int *)((char *)h + chunksize(h) - 4);
}
/* The least size of a chunk, a multiple of the alignment (dlmalloc's MINSIZE). */
#define MINSIZE ((_smallestChunkSize + MALLOC_ALIGN_MASK) & ~MALLOC_ALIGN_MASK)
/* dlmalloc's flags in the low bits of max_fast: whether the arena may hold chunks at all, and in its fast bins. */
#define ANYCHUNKS_BIT 1U
#define FASTCHUNKS_BIT 2U
#define have_anychunks(state) ((state)->max_fast & ANYCHUNKS_BIT)
#define set_anychunks(state) ((state)->max_fast |= ANYCHUNKS_BIT)
#define have_fastchunks(state) ((state)->max_fast & FASTCHUNKS_BIT)
#define set_fastchunks(state) ((state)->max_fast |= ANYCHUNKS_BIT | FASTCHUNKS_BIT)
#define clear_fastchunks(state) ((state)->max_fast &= ~FASTCHUNKS_BIT)
/* A payload's chunk, with the one-word header: headerBytesFor's callers do the same for either header. */
#define request2size(req) \
    ((req) + SIZE_SZ + MALLOC_ALIGN_MASK < _smallestChunkSize \
         ? _smallestChunkSize \
         : ((req) + SIZE_SZ + MALLOC_ALIGN_MASK) & ~MALLOC_ALIGN_MASK)
#define set_max_fast(state, s) \
    ((state)->max_fast = request2size(s) | ((state)->max_fast & (FASTCHUNKS_BIT | ANYCHUNKS_BIT)))
#define get_max_fast(state) ((state)->max_fast & ~(FASTCHUNKS_BIT | ANYCHUNKS_BIT))
/* Whether each piece of system memory follows the last. */
#define MORECORE_CONTIGUOUS_BIT 1U
#define contiguous(state) ((state)->morecore_properties & MORECORE_CONTIGUOUS_BIT)
#define set_contiguous(state) ((state)->morecore_properties |= MORECORE_CONTIGUOUS_BIT)
/* The chunk whose memory `mem` is (dlmalloc's mem2chunk). */
static inline char *blockHeader(char *mem) {
    char *h = mem - sizeof(int);
    if (((ChunkTail *)(mem - 1))->extended == 1) h = mem - LONG_HEADER_BYTES;
    return h;
}
#define mem2chunk(mem) ((igArenaChunk *)blockHeader((char *)(mem)))
/* The bytes of the free chunk before `h`, which lie in the last word of that chunk (dlmalloc's prev_size). */
static inline unsigned int prev_size(igArenaChunk *h) {
    return ((unsigned int *)h)[-1];
}
/* Writes the free chunk's size into its last word (dlmalloc's set_foot). */
static inline void set_foot(igArenaChunk *h, unsigned int size) {
    *(unsigned int *)((char *)h + chunksize(h) - 4) = size;
}
/* Bin `i`, and bin 1, which holds the chunks not sorted into bins yet (dlmalloc's bin_at and unsorted_chunks). */
#define bin_at(state, i) (&(state)->bins[i].header)
#define unsorted_chunks(state) bin_at(state, 1)
/* Makes `h` the only chunk of the unsorted list. */
#define set_only_unsorted(state, h) \
    do { \
        chunkLinks(unsorted_chunks(state))->bk = (h); \
        chunkLinks(unsorted_chunks(state))->fd = (h); \
        chunkLinks(h)->bk = unsorted_chunks(state); \
        chunkLinks(h)->fd = unsorted_chunks(state); \
    } while (0)
/* The top before there is any memory: a chunk of size 0. */
#define initial_top(state) unsorted_chunks(state)
/* dlmalloc's bin_index. */
#define bin_index(sz) (in_smallbin_range(sz) ? smallbin_index(sz) : largebin_index(sz))
/* The bin after `bin` (dlmalloc's next_bin). */
static inline igArenaChunk *next_bin(igArenaChunk *bin) {
    return (igArenaChunk *)((char *)bin + sizeof(ArenaBin));
}
/* The header a payload of `size` bytes needs in pool `pool`. */
static inline unsigned int headerBytesFor(unsigned int size, unsigned int pool) {
    if (size >= SHORT_SIZE_LIMIT || pool >= SHORT_POOL_LIMIT) {
        return LONG_HEADER_BYTES;
    }
    return SHORT_HEADER_BYTES;
}
static inline void setForwardLink(igArenaChunk *h, igArenaChunk *to) {
    chunkLinks(h)->fd = to;
}
/* Records the payload size of a chunk that keeps its `total` bytes, growing a short header's size
 * field into the 12-byte form's when the payload needs it. */
static inline void setChunkPayload(igArenaChunk *h, unsigned int size, unsigned int total) {
    h->size = size;
    if (size >= SHORT_SIZE_LIMIT) {
        h->sizeHigh = size >> SHORT_SIZE_BITS;
        if (h->extended == 0) {
            h->extended = 1;
            h->tailExtended = 1;
            h->mapped = 0;
            h->external = 0;
            h->unused = 0;
            h->poolHigh = 0;
        }
    } else if (h->extended == 1) {
        h->sizeHigh = 0;
    }
    h->words = ((total - ((size + 3) & ~3)) >> 2) - 1;
}
/* Takes a free chunk out of its bin's list. */
static inline void unlink_chunk(igArenaChunk *p) {
    igArenaChunk *fwd = chunkLinks(p)->fd;
    igArenaChunk *bck = chunkLinks(p)->bk;
    chunkLinks(fwd)->bk = bck;
    chunkLinks(bck)->fd = fwd;
}
/* Gives an existing chunk a new size of `total` bytes, keeping its pool and flags. A short header grows to the 12-byte
 * form when the size no longer fits. A 12-byte header whose third word is not needed any more gets the size and the word
 * count of the short form and loses `tailExtended`, but `extended` and `sizeHigh` stay as they are.
 * The last branch asks for `extended` once more, which cannot be set there. */
static inline void set_head_size(igArenaChunk *h, unsigned int total) {
    if (h->extended == 1) {
        if (total - SHORT_HEADER_BYTES < SHORT_SIZE_LIMIT && h->poolHigh == 0 && !h->mapped && !h->external) {
            h->size = total - SHORT_HEADER_BYTES;
            h->words = 0;
            h->tailExtended = 0;
        } else {
            h->size = total - LONG_HEADER_BYTES;
            h->sizeHigh = (total - LONG_HEADER_BYTES) >> SHORT_SIZE_BITS;
            h->words = 2;
        }
    } else {
        if (total - SHORT_HEADER_BYTES >= SHORT_SIZE_LIMIT) {
            h->size = total - LONG_HEADER_BYTES;
            h->sizeHigh = (total - LONG_HEADER_BYTES) >> SHORT_SIZE_BITS;
            h->extended = 1;
            h->tailExtended = 1;
            h->mapped = 0;
            h->external = 0;
            h->unused = 0;
            h->poolHigh = 0;
            h->words = 2;
        } else {
            h->size = total - SHORT_HEADER_BYTES;
            if (h->extended == 1) {
                h->sizeHigh = 0;
                h->words = 2;
            } else {
                h->words = 0;
            }
        }
    }
}
/* Writes a fresh header for a chunk of the arena `self`, tagged with the pool's index: the 12-byte
 * form when the payload size needs more than 19 bits, the pool index more than 5, or the chunk is
 * system-mapped, else the short form. A caller that knows the chunk's `total` bytes but not its
 * payload passes a size of -1; one that knows the payload may pass a total of 0 to take the
 * header's own size. */
static inline void set_head(igArenaMemoryPool *self, igArenaChunk *h, unsigned int size, unsigned int total, int mapped) {
    unsigned int pool = (unsigned int)self->_poolIndex >> 1;
    h->poolLow = pool;
    h->aligned = 0;
    h->gangMember = 0;
    h->prevInUse = 0;
    if (size == (unsigned int)-1 && total != 0) {
        /* Only the total is known: the payload is what the header leaves. */
        if (total >= SHORT_SIZE_LIMIT + SHORT_HEADER_BYTES || pool >= SHORT_POOL_LIMIT || mapped) {
            size = total - LONG_HEADER_BYTES;
            h->sizeHigh = size >> SHORT_SIZE_BITS;
            h->poolHigh = pool >> SHORT_POOL_BITS;
            h->extended = 1;
            h->tailExtended = 1;
            h->mapped = mapped;
            h->external = 0;
            h->unused = 0;
            h->words = 2;
        } else {
            size = total - SHORT_HEADER_BYTES;
            h->extended = 0;
            h->words = 0;
        }
    } else {
        /* The payload is known: `words` takes up what the total has beyond it. */
        if (size >= SHORT_SIZE_LIMIT || pool >= SHORT_POOL_LIMIT || mapped) {
            h->sizeHigh = size >> SHORT_SIZE_BITS;
            h->poolHigh = pool >> SHORT_POOL_BITS;
            h->extended = 1;
            h->tailExtended = 1;
            h->mapped = mapped;
            h->external = 0;
            h->unused = 0;
            if (total == 0) {
                total = ((size + 3) & ~3) + LONG_HEADER_BYTES;
            }
        } else {
            h->extended = 0;
            if (total == 0) {
                total = ((size + 3) & ~3) + SHORT_HEADER_BYTES;
            }
        }
        h->words = ((total - ((size + 3) & ~3)) >> 2) - 1;
    }
    h->size = size;
}
/* A header with all fields 0, also prevInUse, which the callers set: the two fenceposts that close off
 * a top chunk the arena can no longer extend are written this way. */
static inline void set_fencepost(igArenaChunk *h) {
    h->poolLow = 0;
    h->aligned = 0;
    h->gangMember = 0;
    h->prevInUse = 0;
    h->extended = 0;
    h->words = 0;
    h->size = 0;
}
/* Checks the whole heap when it is made and again when it goes out of scope; the allocator entry
 * points make one at integrity level 3 (the arena's friend in the kit). */
class igArenaCheckMallocState {
public:
    igArenaMemoryPool *pool;
    igArenaCheckMallocState(igArenaMemoryPool *p) : pool(p) { pool->checkHeapInternal(); }
    ~igArenaCheckMallocState() { pool->checkHeapInternal(); }
};
/* A gang allocation puts several blocks into one, which goes back when its last member is freed. The block holds a word
 * that nothing uses, a word with its byte count, and the members. Each member has this record 8 bytes before its header:
 * the byte distance from the first member's record, and (first member only) the number of members still allocated. */
struct GangRecord {
    unsigned short offset;
    unsigned short count;
};
/* The bytes from a member's record to its header, and with the word that may be needed to put the next record on a
 * multiple of 8. */
#define GANG_RECORD_BYTES 8
#define GANG_MEMBER_OVERHEAD (GANG_RECORD_BYTES + 4)
/* The gang record of a member, which is before its header, or before the two bytes of its offset when it is aligned. */
static inline GangRecord *gangRecord(igArenaChunk *h) {
    if (h->aligned) return (GangRecord *)((char *)h - (GANG_RECORD_BYTES + 2));
    return (GangRecord *)((char *)h - GANG_RECORD_BYTES);
}
/* chunksize in signed arithmetic, used where the gang allocators find a member's guard word. Retail
 * loads a second -4 there instead of reusing the unsigned mask of the header code, which a signed
 * mask gives. */
static inline int chunksize_signed(igArenaChunk *h) {
    int size = h->size;
    if (h->extended == 1) {
        size += h->sizeHigh << SHORT_SIZE_BITS;
    }
    size = (size + 3) & ~3;
    return size + (h->words + 1) * 4;
}

/* Puts the sentinels of a gang member around its memory `mem`, which then begins behind the head. */
static inline void setGangSentinels(igArenaChunk *h, void *&mem) {
    ((SentinelHead *)mem)->mark = HEAD_SENTINEL;
    ((SentinelHead *)mem)->offset = sizeof(SentinelHead);
    mem = (char *)mem + sizeof(SentinelHead);
    *(unsigned *)((char *)h + chunksize_signed(h) - 4) = TAIL_SENTINEL;
}

/* Rounds a byte count up to 8. The signed parameter keeps the caller's own addition apart from the
 * rounding one (retail adds 12 and then 7). */
static inline int roundUp8(int bytes) { return (bytes + MALLOC_ALIGN_MASK) & ~MALLOC_ALIGN_MASK; }

/* Writes the header of a chunk that a pool hands out whole: half the pool's index, the size of the memory, and the
 * long form when either does not fit the short one or the chunk is `external`. `total` is the chunk's byte count when the
 * caller knows it, else 0 for the header and the rounded size. */
template <class Index>
static inline void initChunk(igArenaChunk *h, Index pool, unsigned int size, unsigned int total, bool aligned, bool gangMember, bool external) {
    h->poolLow = pool;
    h->aligned = aligned;
    h->gangMember = gangMember;
    h->prevInUse = 0;
    if (size >= SHORT_SIZE_LIMIT || pool >= SHORT_POOL_LIMIT || external) {
        h->sizeHigh = size >> SHORT_SIZE_BITS;
        h->poolHigh = pool >> SHORT_POOL_BITS;
        h->extended = 1;
        h->tailExtended = 1;
        h->mapped = 0;
        h->external = external;
        h->unused = 0;
        if (total == 0) {
            total = ((size + 3) & ~3) + LONG_HEADER_BYTES;
        }
    } else {
        h->extended = 0;
        if (total == 0) {
            total = ((size + 3) & ~3) + SHORT_HEADER_BYTES;
        }
    }
    h->words = ((total - ((size + 3) & ~3)) >> 2) - 1;
    h->size = size;
}
/* The same for a chunk of the pool `self` that is not aligned. */
static inline void initBlockHeader(igMemoryPool *self, igArenaChunk *h, unsigned int size, unsigned int total, bool gangMember, bool external) {
    initChunk(h, self->getMemoryPoolIndex() >> 1, size, total, false, gangMember, external);
}

#endif
