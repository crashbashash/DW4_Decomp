# Names: where they come from, and how to change one

How a name is chosen, where it is kept, and how one is changed everywhere at once.

## What counts as a name

A name says what the thing is or does, and reads as if the original team had written it. It needs a reason. Strongest first:

| Source | Gives |
| --- | --- |
| the program itself: [type records](rtti-and-vtables.md), the [description of the classes](reflection-metadata.md), the [script functions](script-engine-lua.md), a message in which a function names itself | the original name |
| the engine's *kit*, the headers of a later Alchemy ([the classes](classes.md)) | the original name in most cases; the older version can differ |
| a library's source or symbols: [Sony](sony.md), [CRI](cri.md#names), Lua, newlib, libpng, zlib | the original name |
| who calls it, and what it does | a good guess |

**A message can mislead.** Several functions name the one they call, not themselves. When two functions use the same message, it proves neither.

Never lower than a good guess: "looks like a getter" is an open question for the page about the subject, not a name. Doubt belongs there too, not into the source.

A name for a virtual function belongs to its place in the vtable. The class that introduces it names it, and every class that overrides it uses the same name.

## In the source

* Functions of a class are members (`beSound::play`), in the kit's spelling where it has one.
* A field has the name the reflection gives (`_infoName`). A structure the reflection does not know has one definition, in the header of the file it belongs to.
* A member known only by its offset is written `f12`, with the offset in decimal. It is a stopgap, and `make hygiene` counts them.
* A structure that shows only a part of a known class must not use the class's name, and needs a reason to exist.
* Text constants are named by their text.

## Where names are kept

`config/SLUS-20836/symbols.txt`, the list everything is built from, is generated ([the list of functions](function-inventory.md)). Names go into tables that are laid over it:

| Table | Row |
| --- | --- |
| `config/SLUS-20836/names/<Subject>.tsv` | address, name, module, how sure (`high`, `medium`), why |
| `config/SLUS-20836/data-names.tsv` | the same for variables, with the rule that gave the name |

An address may be named once. A `medium` row says what else it could be.

**The two spellings.** The table has names in C's form, `<Class>_<Method>`; the source has members, `<Class>::<method>`. `config/SLUS-20836/compiler-names.tsv` connects each address with the name the compiler gives it (`tools/compiler_names.py --write`). So a member may be renamed in the source without the table.

Rules for the tables:

* A function the compiler wrote once for each file that uses it has the owner's class in front: `<Owner>_<Instance>_<Method>`, `<Owner>_igSmartPointer_<T>_Destruct`.
* A class that exists in two libraries takes the library behind its name: `…Bec`, `…Sg`.
* Data of a class are `g_<Class>_metaObject`, `g_<Class>_vtable`, `g_<Class>_callbackList`, `<Class>_className`. `scripts/seed_data_names.py` makes these and the names of texts from the original. A text that occurs again gets a number (`GAMERAM_2`), one that cannot be a name gets `text_` in front.
* Different data that would have the same name keep the address (`g_decodedParticle_00560ac0`). It marks that they are not understood.

## Renaming

1. Change the row in the table.
2. See what would happen, then do it:

   ```sh
   python3 tools/apply_names.py
   python3 tools/apply_names.py --apply --check
   ```

It changes the definition and every use in `src/` and `include/`, the tables that mention the function, and the pages listed in `config/doc-subjects.txt`. Then it builds and compares. For variables there is `tools/apply_data_names.py`.

It leaves alone what only looks like the name: texts (they are part of the original), members, local variables, and words in comments that could be plain English. It refuses, and writes nothing, when

| | Then |
| --- | --- |
| the old name is also an ordinary word in the source | rename the others, or `--generic <old>` |
| names are exchanged and a file does not show whether it has the old or the new ones | `--assume-old <file>`, `--assume-new <file>` |
| a file has some of both | finish it by hand |
| a local variable has the new name | rename the variable |

A change in the *number* of functions goes into the commit's message, with both numbers.
