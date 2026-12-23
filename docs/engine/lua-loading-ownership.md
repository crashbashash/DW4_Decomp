# When scripts are loaded and freed

## One Lua state for a stage

Loading a stage throws the old Lua state away and makes a new one ([the steps](stage-loading.md#loading-it)). All globals and functions of the stage before are gone with it. Four scripts of the stage run in a fixed order, by their name and not by their place in the file:

| Script | When |
| --- | --- |
| `func.lua` | first; holds the functions the stage's other scripts share |
| `boot.lua` | right after it; asks for the stage's files |
| `start.lua` | when the files are loaded and the layers are in order |
| `first.lua` | one frame later, when the managers have started to run |

Nobody looks at what they return. The state of the random numbers, the save data and the progress do not live in Lua, so they stay.

## Finding a script by its name

`beLua::runNamedChunk` goes through all script infos of the stage in the order they were loaded, and looks for the name in each.

- **Every info that has the name runs its script**, one after the other. Within one info, only the first script of that name runs. So a name in two infos means two runs, and the later one's values win.
- A script that fails does not stop the search.
- The result is the last run's. Only when that is -1, which it also is when nothing was found, the file `<stage>/lua/<name>` is tried from disc. So a script can have run and the file still be loaded after it.
- A file must contain `[EOF]`; what follows is ignored.

## Leaving a stage

The managers throw their infos away one after the other, in the order they were registered. What matters for scripts:

1. The messenger forgets its receivers and its delayed messages.
2. The file-list manager forgets its files.
3. `beLua` drops the infos and the state.
4. `beDemoManager` drops its scenes. While it is playing one, it only notes the wish and does it at the end of its update.
5. The models and other controllers follow.

Dropping the scripts alone would leave delayed messages alive, so all three belong together.

The 63 managers stand in this order in memory, in the title as in the lobby; [the whole list, and what else ends with a stage](ownership.md#what-a-stage-change-does). The title (`stagIS10`) has one script info with 10 scripts, the lobby (`stagML11`) one with 64. A stage with more than one script info was not seen.
