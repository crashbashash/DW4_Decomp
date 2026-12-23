# The `.igb` format

Alchemy, the game's engine, stores objects in `.igb` files ("igBinary"). A file holds a graph of objects of any class: models, textures, scripts, sounds, generators, databases. It
names the classes and fields it uses, so a program reads what it knows by name and not by position. The reader and writer are `igIGBFile`
([igIGBFile.inc](../../src/engine/core/igIGBFile.inc)).

The game has 2,272 of these files in its two [archives](afs-archives.md), and `NDMW.IGB` beside them. `scripts/igb.py` reads all of them from the first byte to the last:

```sh
python3 scripts/igb.py NDMW.AFS:622                          # the sections, and how many objects of each class
python3 scripts/igb.py NDMW.AFS:622 --class beGeneraterData  # the objects of a class
python3 scripts/igb.py NDMW.AFS:622 --id 916                 # one object
python3 scripts/igb.py NDMW.AFS --check                      # every file of an archive (make rules)
```

All numbers are little-endian. A file of the other byte order has its cookie the wrong way round, and the reader swaps everything it reads. The sections follow each other without
gaps or padding, so most of them do not start at a multiple of four: a 32-bit read at an even address can show every value 16 bits too high.

## Header

Twelve words. Each section's size in bytes stands beside the number of things in it.

| Word | Holds |
| ---: | --- |
| 0, 1 | size and number of the entries |
| 2, 3 | size and number of the classes |
| 4, 5 | size and number of the objects |
| 6, 7 | size and number of the memory blocks |
| 8, 9 | size and number of the field types |
| 10 | `0xfada`, the cookie |
| 11 | the version in the low half, here always 6, and flags in the top four bits |

| Flag | The file has |
| --- | --- |
| `0x80000000` | an object with general information, the `igInfoList` |
| `0x40000000` | references to other files |
| `0x20000000` | shared entries and an index of them |
| `0x10000000` | names of memory pools |

Most files have all four. 293 of `NDMW.AFS` do not name other files, and two have no information list either.

## Sections

In the order of the file:

| Section | Contents |
| --- | --- |
| field types | `{size of the name, 1, 0}` for each type, then the names. All files have the same 48, from `igObjectRefMetaField` (0) to `igCharMetricsMetaField` (47) |
| alignments | `{size, 1, number}`, the sizes of the names, the names: `VertexArrayData`, `ImageData`, `VertexData`, `sndfBuffer`. A memory block says which one it wants; the program knows the numbers, and takes 16 for a name it does not know |
| classes | below |
| other files | like the alignments. The game's files name only `system` here, once or many times, and no entry uses it |
| memory pools | `{size, number}` and the 46 names of the engine's [pools](memory-pools.md) |
| entries | what objects and memory blocks there are; below |
| entry index | `{size, number}` and a 16-bit entry number for each object and block |
| information | the number of the `igInfoList` |
| objects | the objects' fields |
| memory | the contents of the memory blocks |

### Classes

A record of six words for each class, then for each class its name and its fields.

| Word | Holds |
| ---: | --- |
| 0 | size of the name with its end, always even |
| 1, 2 | version of the class. The reader refuses a file whose class has another one |
| 3 | number of fields described |
| 4 | number of the parent class, -1 for `igObject` |
| 5 | number of slots, the parent's included |

A field is three 16-bit numbers: its type, its slot and its size. The slots count through all fields of a class from `igObject` down, so a class's own fields start where its parent's
end. Only fields that are stored are described. The first two slots are `igObject`'s header and never are, and a gap in the numbers is a field that exists and is not stored.
`data/reflection.json` has the fields of each class in the order of their slots.

When a class has gained or lost fields since the file was written, the reader moves the slots of its children by the difference. A class the program does not have makes the file fail,
unless the registry setting `blindObjects` is on: then the reader builds a stand-in from the description.

### Entries and numbers

Objects and memory blocks are numbered together, from 0. The number is the place in the entry index, and the index leads to an entry:

* an `igObjectDirEntry` names the class (`_typeMetaIndex`) and the memory pool;
* an `igMemoryDirEntry` gives the size, the type of the contents, the alignment and the pool.

Many objects share an entry, which is why the entries are few. The objects stand in the file in the order of their numbers, and so do the blocks. So the first number whose entry is an object
entry belongs to the first object, and so on. Entry 621, a stage, has 50,497 numbers: 38,135 objects and 12,362 blocks, from 1,122 entries.

### Records

Entries and objects are written the same way: `{number of the class, size of the record}`, then the described fields in order. Everything takes a multiple of four bytes.

| Type | Stored as |
| --- | --- |
| `igString` | a size and the text, filled up with zeros to that size; size 0 for no text |
| `igObjectRef` | the number of an object, -1 for none |
| `igMemoryRef` | the number of a memory block, -1 for none |
| everything else | the value |

A reference never leads to the wrong kind: over all files, each `igObjectRef` holds the number of an object and each `igMemoryRef` that of a block. The record has no names, so a field is found by its place in the
class's description. A string moves everything behind it: the offsets in the running object do not apply to the file.

### Memory

The blocks one after the other, each at a multiple of four from the start of the section. A block of a list holds what the list counts: a list object is `{_count, _capacity, _data}`, and
`_data` the number of the block.

## Loading

`igIGBFile::readFile` goes through the sections once. It creates all objects before it reads the fields of any, so a reference can point ahead. A number becomes a pointer in `igRefMetaField::readRawFieldMemory`; for a field that owns its object, `igObjectRefMetaField` counts the reference too. The numbers are gone afterwards. The memory comes last. Then the objects are told, one after the other, that they are complete (`makeConcrete`), and that is where a
class turns what the file holds into what it needs: palettes and colours have their alpha halved for the PS2 there.

An object goes into the pool its entry names. That can be switched off per file (`_useMemoryPoolAssignmentsState`).

## A stage's objects

Which values the files give the fields of the game's own classes, and where these are not the ones the code would set: [values from the files](values-from-files.md).

An object's fields in the file are what the authors set, and the running game changes some: a generator's `_pos` is moved after loading. To find out which file a running game has loaded, compare fields it leaves alone, such as
`_geneEnemyId`, `_startData` and `_callLua` of the generators.

What a stage can show is what its files hold. `beAsTargetModelData`, for one, lists 986 models in every stage, most of which are not there. The models a stage has are its `beModelCtrlInfo` objects, one for
each model, with `beAction2Info`, `beShadow01Info` and others of the same name beside them. `stag0102` has `e_goburi`, `e_ogre` and `e_blosso`; a generator there that names another enemy
creates nothing ([spawning](../systems/enemy-spawn-system.md#putting-another-enemy-into-a-stage)).
