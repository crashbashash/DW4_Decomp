# Lists and interned strings

The containers all engine and game code uses. Sources: [igDataList.inc](../../src/engine/core/igDataList.inc),
[igObjectList.inc](../../src/engine/core/igObjectList.inc), [igInternalObjectList.inc](../../src/engine/core/igInternalObjectList.inc) and
[igStringPoolAlgorithm.inc](../../src/engine/core/igStringPoolAlgorithm.inc).

## Two families

| | `igDataList` and its classes | `__internalObjectList` |
| --- | --- | --- |
| Used by | everybody | the metadata, before the ordinary lists exist |
| Members | count, capacity, block | block, count; the capacity is the size of the block |
| Growth | from 4, doubled below 1,024, then 1,024 more each time | from 4, doubled below 512, then 512 more each time |

A third one, `__internalFunctionList`, holds the functions a registration leaves to run. It multiplies its capacity by one and a half times itself: 4, 24, 864. That looks like a slip for
"one and a half times as much", but it is what retail does.

## Rules callers depend on

- **Growing.** `igDataList::resizeAndSetCount` always makes a new block and copies, even when the old one is large enough. The callers test the capacity first.
- **Capacity 0** frees the block and leaves the count alone.
- **`igTDataList` does not count references**, `igObjectList` does: it takes the new reference before it drops the old, so an object may replace itself.
- **Unused cells are zero.** The object list clears a cell behind the last element after each removal. The
  [memory fields](objects-and-metadata.md#what-a-field-does) rely on it.
- **`get` does not check the position.** `set` does, and leaves the list alone when it is outside. In an object list that test comes too late: the count of the new object has gone up by then, and that of whatever `get` found there down. Insert and remove test it.
- **`appendUnique`** returns the index the object has, new or old. `removeAllByValue` looks at the same index again after a removal, so neighbours that are equal all go.
- **`setCount`** of an object list releases what falls away, and does not refuse a negative number.
- A destructor that runs inside one of these functions may change the list. Most loops keep the count they started with and read the block again.

## Searching

`search`, `sortedSearch` and `fastBinaryFind` get a field object that says which member of the elements to compare. The game's named properties are found this way
([game RAM](game-ram.md#reading-and-writing-a-value)).

- `search` by text returns the first match. By pointer or number it compares the word itself, and null is a value that can be found.
- `fastBinaryFind` returns a position: that of an equal element, or the one where the value belongs. It is not the first of several equal ones. The comparison is
  unsigned.
- `sortedSearch` calls it and returns the element when it is really equal.
- `sortedFind` of a data list uses a comparison function and returns -1 when there is no match.

## Interned strings

An `igStringRef` points at the text of an entry that exists once. In front of the text lie the container it is stored in and a reference count, a whole word here. Null stays null and has no entry. Two
equal strings have the same address.

- The **table** (`igStringPoolAlgorithm`) is a sorted array of entries, not a hash table. The search goes by falling powers of two and adds a reference to what it finds. The table starts with
  1,024 places and doubles.
- The **containers** (`igStringPoolContainer`) are blocks of 16 KB, or larger for one long string. A new string goes into the first container with room, from the front of the first free
  block that is large enough.
- A free block is described by the four bytes *before its end*: the distance to the end of the next free block and its own length, both in words and 16 bits wide. Blocks that touch are joined
  when one is freed.
- A container remembers its largest free block after a search without success, so that it is skipped next time. -1 means it is not known.
- When a container becomes empty for the first time, it is kept. The counter that says so never goes down, so from then on every container that becomes empty is deleted.
- Entering a string does not check for a double. `setString` searches first, and nothing else enters any.
- `destruct` of the table takes for granted that the string is in it. Its search adds a reference to the entry that is about to go, which does no harm.
- A lock guards the table from the start of the object system to its end.

## Open questions

- Whether the game ever passes a negative index or count to these functions is not known.
