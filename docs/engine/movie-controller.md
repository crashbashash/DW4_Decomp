# The movie controller (`beMovie`)

[beMovie.cpp](../../src/game/beMovie.cpp) plays the movies of a stage. The file also holds the voices of `beCriAudio` and the fades of `beCriVolume`
([sound](sound-format.md#besound-runtime-play-stop-commands-and-the-voice-pool)) and the named timers ([model actions](model-actions.md#the-clocks)).

## Per-frame update

Nothing happens while `_playingName` is null. Otherwise player 0's pressed buttons (`bePadData._trigger`)
are read, and Start (`0x0008`) or Cross (`0x4000`) calls `igMovieManager::removeAllInfos`. The movie counts as finished when
there is no manager or `igMovieManager::getMovieState` returns 2 for the playing name (it also returns 2
for a name it does not hold). Once finished, the controller walks the `beMovieInfoData` list of the
ram's `beMovieInfo` (`ram->_parentInfo->_dataList`), runs the Lua chunk named by `_callLuaName` of the entry whose
`_name` equals the playing name, and replaces `_playingName` with the interned empty string. The walk stops early, and
the name is left set, at the first entry that is not a `beMovieInfoData`.

## Message handler

Only the message `PLAY` does anything. It takes the movie name from the message's first string
and does nothing while `_playingName` is already set. Otherwise it walks the `beMovieInfoData` list of the ram's
`beMovieInfo` for the entry with that `_name` and stops, returning 1, at the first entry that is not a
`beMovieInfoData`. For the matching entry, when the controller holds a movie manager, it

1. creates an `igMovieInfo` named `Movie Player` with the codec type `igCriMovieCodec` and the entry's name as its
   path, and offers it to the insight core (`igInsightCore::appendInfo`);
2. asks `LAYERCTL` for the node of the entry's `_parentLayer` (`GETLAYERNODE`) and takes that layer's first child as
   an `igAttrSet`;
3. takes the new movie's scene graph as an `igAttrSet`, appends it to the layer node and removes it from the viewer's
   scene.

Each step that fails ends the message with 1 and no name set. On success, or when there is no manager, the entry's
name is interned into `_playingName`.

## Open questions

- `beCriAudio::suspend` passes the voice's audio type and the ADX-file flag on to `igAdxAudio::getOutVolume`, which reads
  only the handle: retail leaves them in the argument registers, and the source reproduces that with a two-argument
  declaration. The same holds for the flag passed to `igAdxAudio::getStatus`.
