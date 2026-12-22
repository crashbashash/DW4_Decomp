# Pooled strings and the ordered token table

The interned strings are the kit's `igInternalStringPool` (the pool,
[igInternalStringPool.inc](../../src/engine/core/igInternalStringPool.inc)), `igStringPoolAlgorithm` (the ordered table)
and `igStringPoolContainer` (the storage, both in
[igStringPoolAlgorithm.inc](../../src/engine/core/igStringPoolAlgorithm.inc)); an `igStringPoolItem` stands in front of
each text. All are declared in `include/dw4/core/igInternalStringPool.h`. "Chunk" and "header" below are the container
and the item.

The combat unwind table also identifies the complete 116-byte
[deleting string-wrapper cleanup](../../src/engine/attrs/odl/igViewportAttr.inc):
it preserves both owner and header arguments to the final-release bridge.
See [cleanup identities](../systems/combat-reference-helpers.md).

## Pool and token ownership

The 16-byte public pool stores table +0, chunk-chain head +4, default block
size +8 (16,384), and allocator +12. Construction selects the allocator through
the existing global mode/fallback path, allocates a 24-byte table with initial
capacity 1,024, and a 36-byte first chunk. The body has allocation-failure branches.
Pool destruction walks chunks,
captures next before each destructor, destroys the table and optionally deletes
the pool when its signed low-16-bit deletion flag is positive.

Interning null returns zero without lookup or allocation. Nonnull input first
uses retaining lookup. A miss measures length plus terminator, allocates chunk
storage, copies bytes and registers the new header. The allocator's first output
(a2) is the chunk pointer; its second (a3) is the string header. Token is header
+8; header +0 stores chunk owner and +4 the full 32-bit reference count,
initially one. Existing-token lookup increments this count in the search body.

## Ordered table and synchronization

The table is an ordered header-pointer array, not a hash map. Fields are pool
owner +0, count +4, search step +8, capacity +12, array +16 and cleanup counter
+20. Construction obtains the array through allocator virtual slot +216.
Search halves its stored step, compares input bytes with candidate header +8,
retains a match and publishes token/index outputs. A miss publishes insertion
position but leaves the token output untouched; `containsString` initializes it to zero.

Insert doubles a full array's capacity, moves the suffix, stores the header,
increments count and advances search step at power-of-two boundaries. Erase
decrements count, moves the suffix and halves step when count falls below it.
`setString` initializes owner/reference fields and searches for placement; it
ignores the found flag, so duplicate text still inserts a header and retains
the existing matching header. `destruct` assumes membership; it has no
missing-header check before erase.

Lookup, entry, removal and `reportEmptyContainer` acquire/release optional
global synchronization at `0x5871c8`, re-reading it at the observed points.
`enableLock` lazily creates/publishes it or clears/releases it with the
low-23-bit object destruction rule. Concurrency behavior is not established.

Empty-chunk notification initially increments the cleanup counter without deleting
the chunk. With a positive counter it unlinks the head or a later chunk and calls
its destructor. Header release removes the token from the table, measures payload
length plus nine bytes, releases storage, then consults chunk byte +32 to decide
whether to notify the table. The removal's retaining search occurs before
erasure, so that count write is preserved even during final release.

## Cold registry interning and erase

The cold messenger chain runs through the pool, table, chunk and string-result
bodies, using the factory/memory/registry/object/generic-list,
selection/dispatch, queue/expiry and context-nesting bodies above them. All initial
owned names go through the original interning bodies, and the initial record name
triggers the lazy pool, table and chunk construction.

Group names reach cached lookup, exact-size or oversized additional chunks
according to their length. String append/retrieval through the typed string
channels returns text byte-equal to, and pointer-identical with, the registered
group name, with a positive header count and membership in the ordered table.

SetName/final release of a separate 20,000-byte name goes through table erasure,
free-list coalescing, empty notification, reuse and deletion of an empty non-head
chunk. The table count is unchanged afterward and the chunk deletion tail reaches
its delete service.

Concrete field/registrar, allocator/free, byte/string comparison/length and
synchronization primitives are separate services. Whether resetting messenger
objects releases every concrete owned name is not established, nor is hardware
concurrency.
