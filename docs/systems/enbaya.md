# Enbaya: compressed skeleton animations

Most of the game's skeleton animations are stored in the format of Enbaya, an animation compression library
the Alchemy engine embeds (`src/engine/enbaya/`). One stream holds a whole animation: for every bone (a
*track*) its rotation as a quaternion and its translation, sampled at a fixed rate. There is no scale. An
`igEnbayaAnimationSource` carries the stream inside an `.igb` file, and every track of the animation reads it
through an `igEnbayaTransformSource` that knows the track's number.

## Idea

A track has seven *channels*: the quaternion's x, y, z, w and the translation's x, y, z. Three steps make them
small:

1. Every channel is rounded to a whole number of steps. The step (`_scale`) is twice the error the
   compression tool was allowed, one size for the whole stream.
2. What is stored is how the movement changes, not where the bone is. Between two keys a channel moves by its
   *delta*; the stream holds only the *changes* of that delta. A bone at rest or in even motion has none.
3. Most channels do not change at most keys. A *change mask* of seven bits per track says which do, and the
   stream holds the places where that mask flips.

All numbers left are small whole ones, and each is written in as few bits as it needs.

## Stream

A stream is an 80-byte header and fourteen blocks. All words are little-endian.

| Offset | Field |
|---|---|
| +0 | room for the object's virtual table, written when the stream is taken into use |
| +4 | number of tracks |
| +8 | step size (float) |
| +12 | duration in seconds (float) |
| +16 | keys per second |
| +20 to +32 | sizes in bytes of the first key's codes, bytes, shorts, words |
| +36 to +52 | sizes of the changes' codes, nibbles, bytes, shorts, words |
| +56 to +68 | sizes of the run lengths' codes, bytes, shorts, words |
| +72 | size of the first change masks |
| +76 | room for the address of the data |

The blocks follow in this order, the widest numbers first, so that each block is aligned as long as the
stream is:

1. words of the first key, the changes, the run lengths;
2. shorts of the first key, the changes, the run lengths;
3. codes and bytes of the first key;
4. codes, nibbles and bytes of the changes;
5. codes and bytes of the run lengths;
6. the first change masks, one byte per track.

## Numbers

The three kinds of number each have a block of 2-bit *codes*, four to a byte with the first in the high bits,
that says how the next number is stored.

| Code | First key (signed) | Run length (unsigned) | Change (signed) |
|---|---|---|---|
| 0 | 0 | 0 | 0 |
| 1 | next byte | next byte | 1 |
| 2 | next short | next short | next nibble |
| 3 | next word | next word | -1 |

A change's nibble (high half of the byte first) covers the rest of -9 to 8. The nibbles 2 to 7 and 8 to 14 are
the numbers 2 to 7 and -8 to -2; nibble 1 stands for 8 and nibble 15 for -9, because the codes already cover 1
and -1. Nibble 0 means "larger": the number is the next byte. In that byte 1 to 8 stand for 128 to 135 and -1
to -8 for -129 to -136, which the nibbles had made free; other values are themselves. Byte 0 again means
"larger", the next short; short 0 means the next word.

No number tells its size after the fact, but the codes do, so the readers can go backwards as well as forwards.

## Decoding

The decoder (a *context*, one per playing animation) keeps 96 bytes per track: two keys, the seven deltas and
the change mask. A key is a quaternion, a translation and its time in seconds.

**First key.** For each track in turn, seven first-key numbers are read and multiplied by the step; the
quaternion is made a unit one. Both keys of the track are set to the result with time 0. The deltas start at 0
and the masks at the stream's first change masks.

**Next key.** For each track, and each channel whose mask bit is set, a change is read and added to the
channel's delta. The new key is the last key plus delta times step, its quaternion made a unit one again; it
replaces the older of the two keys. Its time is its number over the key rate, but never past the duration. The
added error of normalising a quaternion that is already rounded is not corrected anywhere: a key depends on
the path the decoder took to it.

**Masks.** From the second step on, the masks are first brought up to date. All mask bits, key after key, track
after track, channel after channel, form one long row, and a run length counts how many of them stay as they
were at the key before. The bit after the run flips, and the next run length is read. A run may span any number
of keys.

**Seeking.** A request inside the interval of the two keys costs nothing. For a later time the decoder steps
forward key by key. For an earlier time it steps backward the same way, subtracting the changes it reads in
reverse; but it starts over from the first key when the time is nearer to 0 than to the present one, or lies in
the first interval while the present one does not. When the direction turns, the masks at hand are still the
right ones, so the run length in use is only passed over once more instead of being applied.

Stepping backward leaves out track 0, though stepping forward reads changes for it. Its delta keeps its value,
and if it has changes, the readers fall behind by as many, so all tracks go wrong until the decoder next starts
over. This is an error of the library, and playing backward by small steps shows it.

**In between.** The animation source mixes the two keys by the time's place between them: the translation
linearly, the quaternion by spherical or linear interpolation, as the source's interpolation methods say. The
play mode (repeat, clamp, bounce, ...) has already turned the playing time into a time inside the duration.

## Memory

A context is built for a number of tracks and reused: the engine keeps a pool of them for each number of bones.
A context must start on a 16-byte boundary, because the two vector routines that make the keys load whole
quadwords.

The library can read its stream from the EE's 16 KB scratchpad: it then points its readers there, and the
track states too when they fit behind the stream. In this game the step that would copy the data there is empty
and the engine leaves the option off.

## Open questions

- The stream's virtual table has a last entry that does nothing and that nothing calls.
- What the unused word in front of the context's track states is.
