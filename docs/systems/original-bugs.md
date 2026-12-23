# The original's own bugs

Mistakes of the game itself, not of this source: the functions are byte-identical, so the source does what the disc does. A row is
here when what was meant can be shown: by code beside it that does it right, by a text of the game, by a column of its databases.
In the source each one is a comment that begins `A bug of the original:`; `grep -rni "a bug of the original" src` finds them all.

**Is it reached?** What stands down to "Several players and one script" belongs to the game as it was sold; a row says so where it is hardly ever met or was only read. From "In the engine" on, a column
or the heading says whether the disc gets there. "No" has its reason beside it: nothing calls the function, or no file on the disc has the class.
Calls were looked up in the program itself (every jump, and every place that holds a function's address), classes by their names in the disc's 2,273
`.igb` files. "Not known" means that nobody has looked far enough.

Who writes the game anew also needs [what it relies on](#what-the-game-relies-on) and [what is left over](#left-over).

## Fighting

| Where | What happens | What a player notices |
|---|---|---|
| [`beNDMWGameRam::recomputeStats`](../../src/game/beNDMWGameRam.cpp), `MAHITEIKOU` | A core's protection against stun is a number below 0, and every number below 1 is set to 1. The one against poison has no such test and works. | Cipher, Astral and Wizard Cores, Mythlandia and the Talis of Order do nothing against stun. |
| the same place | The Speed techniques' gain is added to this value, which makes a stun likelier and longer. The enemies' side counts it as their own chance to stun. | A player under Speed is stunned more easily. |
| `E2PSTUNTIME` | An enemy attack's own chance to stun (`MAHIRITSU`) is read only for magic. | Attacks made to stun, with 80 or 90 in the database, stun like any other blow. |
| `E2PDAMAGE`, magic | The critical bonus is `(damage + 90) / 100` where a physical hit has `damage * 90 / 100`. | A critical spell of an enemy adds about 1 % instead of about 90 %. |
| the same place | The draw is compared the wrong way round. | Nothing, because of the row above: the weaker an attack's critical rate, the more often it is critical. |
| `E2PATKDWNTIME`, `MEICHURITSU` | An enemy's Freeze takes a share of the player's hit rate off the critical rate. The player's own Freeze takes a share of the critical rate. | Under Freeze hardly any hit is critical, and none misses more often. |
| `P2EATKDWNTIME`, `SUBAYASA` | The speed an enemy loses to Freeze is worked out and stored, and nothing reads it. | Freeze does not slow enemies, though its text says so. |
| `P2ESKILLUP` | Whether the hit landed is passed along and not looked at; the table's lower chances for such hits are never read. | A blocked or useless hit trains a skill as well as a good one. |
| `beNDMWMdlPEBase::onPreMessage`, `CLEARMETAL` | The slowdown of the metal rooms ends without a new calculation of the player. | Attacks stay slow until something else has the values worked out again. |
| `beNDMWMdlPlayer::onGenerate` | A new model of a player clears the raised and lowered values except the resistances and the attack delay. | Hardly ever anything: leaving a stage clears them too. |
| two scripts of [the last fight's first stage](../../lua/11-bosses/04-boss04-devimon-1_e751/015-boss-devl1b.lua), `f_devl1b` in `stagBS04` | They send three models the sequence `SQ_DROUND1`, which only the boss himself has, and the game does not test whether it found one. In [one of them](../../lua/11-bosses/04-boss04-devimon-1_e751/024-boss-devl1b.lua) the first model is left out by a slip, `RamNof` for `ramNo`. | Not known. It was read, not seen. |

## Items and what is left behind

| Where | What happens | What a player notices |
|---|---|---|
| `beNDMWItemInstant::use` | The two plugs for more MP are counted with the two for more HP. | MaxMP↑Plug shows the effect for MP and raises the HP. |
| `beNDMWGameRam::recomputeStats`, `SEISHIN` | The board's revision is left out for this one value. | The revision of a Mana Board does nothing. |
| the same function, `LUCKRITSU` | Worked out and never read. Only the Talis of Chaos has it. | Its luck does nothing. The Rack Boards work: the scripts look for them. |
| `beNDMWItemRevisionPocketBase::rollPocket` | The draw for five sockets must be 1 exactly, and the level moves every draw down. | Four sockets grow more likely with the level, five do not. |
| `beNDMWGameRam::onMessage`, `BKCHIPBITEXP` | At level 1 and 999 the backup chip's EXP is not written. | The chip gives the EXP of an earlier one that nobody picked up. |

## Menus

| Where | What happens | What a player notices |
|---|---|---|
| `beNDMWStatusMainSlot::previewSlotDevice` | After showing the values without the core, the chips go back in and nothing is worked out again. | Who points at taking the core off and then leaves it on goes without its chips' values for a while. |
| `beNDMWStatusCtrlBaseEquip::previewEquipment` | The chips in the old weapon or core still count, though a change takes them out. The shop does it right. | The values shown for another weapon or core are too high. |
| [the status icons](../../src/game/beNDMWMdlPEBase.cpp), `showStatusIcon` | Eight can stand in the row at once, and there are sequences for six places. Behind the six names the table has zeros, and such a zero is sent as the name of the sequence. | The seventh and the eighth get no sequence, and so no place of their own in the row. It takes seven of poison, Freeze, Power Down, Bind, Resist, Speed, Power Up and the metal rooms' slowdown on one model at once. What the console then does with the empty name has not been seen. |
| `beNDMWLoadIntf2SelSlot::refreshSlotMarks` | It is given the card's number and takes it for the place on the screen. With a multitap these differ. | A card pulled out while the game uses it: another slot's mark goes out as long as the message stands. |
| `beNDMWSaveIntf`, the answers | For the Japanese and the European texts it asks for the two answers the wrong way round. The American texts are exchanged to fit. | Japan and Europe: who saves over an old game is offered "Save.", and for a free box "Record over it.". America: nothing. Read from the programs and the texts, not seen. |
| `beNDMWLoadIntf2`, a new Digimon | Its number is the time, in which all of one frame are equal. | Two players who confirm in the same frame get the same number, and the screens tell Digimon apart by number and name. If the names are the same too, only one of the two can be called up again while the other plays. |

## Camera, walls and sound

| Where | What happens | What a player notices |
|---|---|---|
| `beCameraCtrl::onMessageText`, `SHAKE` | A shake that takes over from another takes the shaken camera for the resting one. | The camera stays a little out of place until it moves on. The quake in a quest dungeon does this three times. |
| [`beHitLandModel`](../../src/game/beHitLandModel.cpp), `AngleBetween` | The angle that should shorten the push off a wall is taken between the wall's normal and itself. | A wall met at a slant pushes too far. |
| `beBaseInfoRam::startTimer` | A timer started again while it runs keeps the time of its last step. | A model whose fade is cut short by another fade takes that much longer to go. |
| `beCri::playEffect` | "Start the next sound paused" is one switch for all sounds. While music waits for the old one to fade, an effect can use it up. | The music may start at once instead of on its cue. |
| `beCriAudio::getStatus` ([beMovie.cpp](../../src/game/beMovie.cpp)) | Of the states a sound of a bank can be in, "notes still to come and voices sounding" is left out and counts as over. | A sound with a pause in it can be cut off at the note after the pause. Read, not heard. |
| `beModelCtrlSCSound::start` ([beModelCtrlSC.cpp](../../src/game/beModelCtrlSC.cpp)) | It reads the answer to its request for a sound without asking whether there is one. `beSound` gives none for a sound the stage does not have. | Nothing is known to come of it: the sound is not played either way. On the disc 22 pairs of a model and a sound, in five stages, can do this. |
| the scripts of the valley river | `"15/F<0.2>/F<3.0>/F<60.0>,10"`: the delay stands inside the quotes. | The shake starts ten fields early. |

## Several players and one script

These are in the scripts, so the source has no mark for them. They were read, not played. Nothing shows what was meant instead, but each ends in a dead end or a loss.

| Where | What happens | What the players notice |
|---|---|---|
| [the Guard Room](../../lua/12-goblimon-fortress/01-fortress-gate_e772/000-dm-run-sq-swof.lua), `stagGF01` | The gates shut when the last player walks in, and open when both groups of guards are beaten. Whether that has happened already is not asked. | One waits at the entrance while the others break the box and beat the guards. When he follows, the gates shut and stay shut. Only a Gate Disk or the title leads out. |
| [the lever](../../lua/02-valley-overworld/01-stag0101-valley-entrance_e614/002-flag-38-set.lua) and [the way to the fortress](../../lua/02-valley-overworld/01-stag0101-valley-entrance_e614/004-flag-505-set.lua), `stag0101` | Each starts a scene the first time and neither asks whether another is running. | If one pulls the lever just as another comes near the fortress, both scenes wait for the panels at the bottom and nobody can move again. |
| the same lever | Its scene makes all players stand, those too who are falling over beaten. | Such a player stands with 0 HP. If all take an exit before he is healed or hit, the change of stage waits for ever. |
| the gates with four buttons, such as [this one](../../lua/02-valley-overworld/04-stag0104-valley-cliff_e635/015-flag-41-set.lua), `stag0101`, `stag0104`, `stag0202`, `stag0204`, `stag0304` | A button waits for every player in the game, for a fallen one too. | With one of them down the gate stays shut until he is raised or the stage is entered anew. |
| [the door with three buttons](../../lua/10-quest-dungeons/01-dngq1b1e_e433/027-door-d1-sq-onloop.lua), `dngq1b1e` | All three must be down together. With one or two in the game the [stage's start](../../lua/10-quest-dungeons/01-dngq1b1e_e433/018-layer-setup-msg-61000.lua) presses the ones they lack, but it counts who is in the game, not who stands. | With one of two or three down, or two of four, the only way on stays shut while the quest's clock runs, until somebody is raised or the stage is entered anew. |
| [Blossomon's gate](../../lua/02-valley-overworld/02-stag0102-valley-crossroads_e621/012-enemy-blosso.lua), `stag0102` | It shuts when all who live are inside. Who lies in the pit before it does not count. | He misses the fight. |
| [the console](../../lua/12-goblimon-fortress/03-fortress-leomon_e786/003-damage-calc-msg-64006.lua) in `stagGF03` | It loses its HP at the first blow, but opens the gate only when no scene is running. | A blow during a scene uses it up. The gate stays shut until the stage is entered anew. |
| [the boat](../../lua/02-valley-overworld/03-stag0103-valley-river_e628/004-model-seq-to-stag0102.lua), `stag0103` | When its strength is gone, all players fall as if beaten, whatever HP they have. | Each leaves a backup chip with all his bits on the river, and all stand before it again. Alone it is the same. |
| [Apocalymon's stone balls](../../lua/11-bosses/01-boss01-apocalymon_e730/009-boss-apocaly.lua), `stagBS01` | The second half begins when a ball breaks and no other is there. A ball that is still falling apart counts as there. | If the last two of the five break within about 20 frames, the second half does not come. He can be beaten in the first. |

## In the engine

What follows from those the game reaches has not been looked into, except where it says so.

| Where | What happens | Reached? |
|---|---|---|
| `igSorter` | "By texture and distance" orders by distance alone, "front to back" goes back to front. The game's viewer asks for neither. | No: the viewer sets neither way (`igViewerRenderer`) |
| `igProjectiveShadowShader`, `buildBlurQuads` | The rings of the blur are put in the wrong places: of 19 squares the first 12 are filled, some twice, and 7 never. The game's shadows are not blurred. | No: the squares are made and never drawn |
| `igGeometry::updateUsageFlags` | Clearing a flag keeps that flag and clears the others. | No: its one caller sets a flag |
| `igTimeSwitch::getNode` | `CLAMP` runs on into `BOUNCE`. | No: no file has the class, nothing makes one |
| `igMorphInstance` | A morph that moves only normals does not make them unit length again. | No: no file has the class, nothing makes one |
| `igEnvironmentMapShader2` | Only the first few pixels of the mask are ever asked. | No: no file has the class, nothing makes one |
| `igMultiTextureShader` | A test alone also stores its result, through a null pointer. | No: no file has the class, nothing makes one |
| `igBumpMapShader` | One way out leaves five vertex components locked. | No: no file has the class, nothing makes one |
| `igIntersectTraversal` | One path asks an object that is not there for its lengths; one test for weights is the wrong way round. | No: both are for `igGeometryAttr2`, which no file has |
| `igAttrPool::getSharedAttr` | The test for the kinds of attributes that must not be shared is the wrong way round. Nearly every attribute comes back unshared, and the first of the kinds that must not be shared is shared. | Yes: when the viewer takes up a scene. What it costs has not been measured |
| `igGeometryAttr1_5::makeConcrete` | The array of strip lengths is released twice. | Not known |
| `igAdxFile::fread` | Reading through the buffer of 128 KB is right for a request within two buffers. One that needs a third writes a whole buffer at the end, past the place it was given; after one that went on into the second and ended exactly with it, the next skips a whole buffer of the file. | No: none of the 40,167 requests the disc's `.igb` files make is over 128 KB, and none ends at such a place |
| `igPsx2AudioContext` | More than 256 changes in one batch are lost; an answer is longer than its buffer; a bad path is not freed. | No for the path: nothing gives it sounds to load. For the others not known |
| `igPsx2VisualContext::softwareBlendVertex` | Vertices blended by the CPU are stored over the pointer to them. | No: nothing calls it |
| `igPsx2VisualContext::getColor` | It gives alpha first and red last. | Not known |
| `igPsx2VisualContext::prepareVertexStream`, `bindSpriteData` | A vertex with four blend indices is prepared with three. Sizes of sprites in whole numbers are mostly not reported as such. | No: both are for `igVertexArray2`, which no file has |
| the same class, statistics | Nearly every colour counts as redundant, a repeated ambient colour as a render side; lighting, blending and shading read the counter of the colours, just cleared. Of several captures only the first is released, again and again. | No: nothing asks for the numbers |
| `igPsx2VertexArray1_1` | Asked for the rotations of sprites, it gives their sizes. | Not known |
| `igVertexArray1_1` | Blend indices are stepped by the number of weights. | Not known: only when a format has more of one than of the other |
| `igIndexArray` | A change of the index size misreads the old indices. Positions are cut to 16 bits. | No: nothing changes an index array once it is read |
| `p2DrawParticles` | Particles of which only a part of the array is drawn get twice their alpha, and are turned by the word behind each size instead of their rotation. No kind of particle on the disc has a rotation. | Not known |
| `p2SetColourMask` | Masks red by the wrong bits when it draws into the second buffer. | Not known: only in a picture of 16 bits, with red alone or in part masked |
| the memory pools' reports | The freeing of a block is called an allocation, an invalid block is shown by the pool's number, and a damaged heap or a refused group of blocks is printed without the right address or size. | No: only in the text of messages to the developers |
| `igMedia::findMedia` | The test of its loop is the wrong way round: with one medium it also looks in front of the list, with more it looks at none. | Yes, harmless: there is one medium, and it takes every name |
| `igMediaFile` | Reading in the background answers twice for a file that is not open and reads a binary file twice. | No: nothing reads this way |
| `igMemoryRefMetaField::isAlikeCompareDeep` | Compares four times as many objects as there are. | No: nothing compares objects deeply |
| `igCallStackTable::setCount` | Cutting the table back fails whenever something is in it. | No: part of the event tracker, which is off |
| `igMemoryDictionary` | Once the table has grown, the search for an address that is not in it goes through the whole table. | Not known |
| `igIGBFile`, writing | The names of the external directories for the other byte order: the last length stays as it was. | No: the game writes no such file |
| `igPsx2Media::setHandlePath` | A path that gets the disc's device put before it is not made capitals to its end: the last one or two characters stay. | Not known: harmless where the name is in capitals already |
| `igStringTable::setCount` | Cutting the table back to fewer strings fails: it looks at the first character only. | No: it is only ever emptied, which works |
| `igStackMemoryPool`, groups of blocks | When there is no room for the padding of all, the blocks of a group get addresses over one another. Freeing the top group leaves its lowest block's size behind, so the pool's next frees reckon with a wrong size. | No: nothing asks for a group |
| `igMemoryDirEntry::writeMemorySpecial` | Writing for the other byte order, the block that ends the section exactly stays swapped in memory. | No: the game writes no such file |
| `igResource`, loading in the background | A file that everybody has unloaded before its turn stays in the list, never read. The game unloads only what has been read. | No: see there |
| `igEventTracker` | The table of member names is never set up; the one of source files is, twice. `formatEvent` gives `strncat` the size of its buffer as the number of characters to add, so a long event is written past the end. | No: it is off: the settings in the program do not ask for it |
| `igFile::setSearchPath` | Taking the search path away frees it and keeps the pointer; only the shutdown does so, and nothing sets a path after it. | No: see there |
| `igDriverDatabase::readLine` | Reads on behind a text in memory whose last line has no line break. | No: only shader descriptions are read from memory, and the disc has none |
| `igPageMemoryPool` | The addresses of a report run ahead of the pages. | No: only in a report |
| `p2gs` | `SIGLBLID` is written 16 bytes behind the register. | Yes: once, when the display opens. What follows is not known |
| `beMessenger` | It remembers the receivers of the last 64 addresses. A message to many that makes them send to 64 others loses its own list while it is still going through it. Whether a fight ever has so many kinds of models at once is not known. | Not known: see there |
| `igPsx2File::fgetc` | In a binary file one byte is read into a number of four, whose other bytes stay what they were. | Not known: the program's own settings are read from memory, not from a file |
| `igObjectRefArrayMetaField`, the copies | A copy ends at the first place that is empty on both sides. An object the source lacks is released twice. The shallow copy copies missing objects deeply. | Not known |
| `igRefMetaField::convertMemoryToString` | Of several references it prints only the first, once, behind the headers of all. | No: nothing calls it |
| `igUnsignedIntMetaField`, `igUnsignedShortMetaField`, `igUnsignedLongMetaField` | As text, the first has a `d` after its number, the others print large numbers as negative. | No: nothing asks for a value as text |
| `igArenaMemoryPool`, `igMallocMemoryPool`, `gangAlloc` | With guard values around the blocks, three or more asked for together can run past their memory. | No: nothing asks for a group, and the guards are off |
| `igMemoryPool::updateGlobalStatistics` | Freed blocks are taken off the count with overhead without theirs, so that count stays too high. | Yes, harmless: the number is only shown in reports |
| `igMemoryPoolContext` | A further option overwrites the options before it. Only one descriptor is cleared. | No: the settings in the program give no options |
| `igElfFile` | The number behind the last section or symbol passes the test. Names with templates lose what follows, commas stand where none belong, and one printout lacks its index. | No: part of the event tracker, which is off |
| `beFont::convertToUnicode` | A line feed right after a single first character is lost. | Not known |
| `p2FreePool` | When the renderer closes, the packet size of VIF0 is reset three times, those of VIF1 and the GIF never. | No: only the end of the program would close the display |
| `p2ReadTexture` | Of a texture with 8 bits only an eighth is read. | No: nothing reads a picture back |
| `p2StoreImage` | Of an image read back from the GS the last quadwords, up to seven, are left out when their number is not a multiple of eight. Images above 65,535 quadwords can lose as many. | No: nothing reads a picture back |
| `P2_VARIANT_KEY` | One setting of the local lights in every two has the number of a setting of the spot lights, where the numbers tell the kept states apart. | Not known |
| `P2_KEY_TEXGEN` | In the same key, the way texture coordinates are made shares a bit with the texture's function. With some functions two ways get the same number. | Not known |
| `p2OpenDisplay` | The HD mode has the size of 1080i and the number of 576p. | No: the game asks for the usual television picture |
| `igSystemMemory::dumpBlock` | It prints the state of the arena's first pages instead of the block's, and leaves out a last line that is not full. | No: nothing calls it |

## In the libraries

| Where | What happens |
|---|---|
| `sceDread` | waits for an answer that cannot come when its call fails |
| `sceMcInit` | hangs when the memory card's module does not answer |
| `sceSymlink`, `sceReadlink` | take the send buffer under the number of `sceRename` |
| the reboot handlers | adding and removing one report the same error in two forms |
| `scePadReqIntToStr` | reads one name past its table |
| libmpeg, `_rix_111` | where the brightness between four pixels is mixed with what is there, only the first row is rounded properly, the others a little too low. A film can be one step darker in such places |
| `kprintf` | prints zeros for `%f` and `%e` |
| `cvFsGetDevName` | returns a name past its table for a handle it does not know |
| seven functions of `cvFs` | go on without a table of functions when the device is not found; the version functions ask for a device whose name is not there yet; making a folder has buffers of 48 bytes |
| `ADXERR_ItoA`, `SVM_ItoA` | give an empty text for every number, so error messages end without it |
| `SVM` | looks at the wrong argument for the kind of service, and leaves two kinds out; a function cannot be removed again |
| `ADXHDR` | gives the first loop for every loop of a file |
| `ps2rna`, `dvci`, `dtr` | the sound object is destroyed once for each channel; a closed stream stays noted; a total is always 0 |
| `SNDF_GetPortSizes` | gives back two lists and fetches one: the second is what was in the buffer before |
| `SNDF_ExecServer` | sends the last command of a full queue, the 128th, twice. The game queues at most four for a sound it starts, so it would need some thirty different sounds between two sends |
| the ADX encoder | writes through the last filter when none is free; a header never shrinks again |
| memory files (`MFCI`) | are given their size in sectors where bytes are read |
| the movie player's clocks (`sftim`) | the one that counts the application's frames, `SFD_SYNCMODE_USR_FRM`, always answers "not playing", for nothing reads the count. The game's movies go by the sound |
| time codes with dropped frames | at 59.94 frames a second reading one drops two numbers a minute, writing one four; writing takes an hour and ten minutes for one frame too short |
| `mwply_SetSeqSizeCbFn` | stores the object for the callback in the callback's own place and then overwrites it |
| `mwPlyEntryDecExecCb`, `mwPlyEntryDecSkipCb` | test the player after they have used it |
| `MWSST_Reset`, `MWSST_Destroy` | stop the sound with the wrong handle |
| `sfply_ChkCondDfl` | looks for the end mark one entry too early, so every start notes an error |
| the search for the next picture (`startcode.c`) | means to pass over a B picture and asks the wrong bits, so it stops there |
| `SFXZ_GetZfrmRange` | leaves the farthest depth unset when a part of the file is missing |
| `CFT_MakeArgb8888Alp3110Tbl` | does not scale the first of its three alphas, so that it is nearly 0 |

## Never met by the game

A mod or an edited save can reach some of these.

| Where | What would happen | Why it does not |
|---|---|---|
| the name entry, rows 24 to 29 | Í is there twice and Ë not at all | the letters are always the English ones |
| `beCriVolume::stepSndfLevel` | a sound of a bank that fades in stays almost silent | the one sound the scripts fade in is a stream |
| `beSvWriteMediaApi::update` | a failed flush writes the save once more behind itself | only a card that fails at that moment |
| `beTargetObj::findFacing` | someone straight ahead counts as far to the side; for enemies it reads a missing list | every search asks for the nearest |
| `beFileListInfoManager::loadNextFile` | a test meant to put other infos before the scenes never holds | the scenes are in a list of their own by then |
| `beLuaState::runFile` | the character `0` is written where the end of the script was meant | the length is passed as well |
| `p2UploadGsRegistersGif` | sixteen registers at once set none | no caller sends more than ten |
| `p2LoadTexture` | an image of 4 bits that is twice as high as wide gets too little memory | all images on the disc have 8 bits |
| `p2AdjointMatrix`, `p2InvertMatrix` | the determinant is wrong, because two of its terms are taken off instead of added; an inverse is wrong by that factor | used only with the setting `useCpuLightLoading`, which the game's own settings leave off |
| `igVertexArray2Helper::compressVertexData` | the error it reports for vectors of an unsigned kind is far too large | no file has such an array and nothing makes one |
| the choice of the drawing program (`renderState.cpp`) | a square root is taken where bits should be counted, so a setting of the lights reads behind its table | the game's vertices are not of the kind that needs it |
| `igMovieManager::removeInfo` | with two movies running, the first to stop throws away the kept list of renderers, and the second reads it | the opening is the only movie, and `beMovie` starts none while one plays |
| `igMovieManager::buildScene` | a movie higher than wide is shown wide | the disc has only the three openings, 640 x 480 |
| `igBitmapFont::rasterize`, texts of 16 bits | a text that fills its array loses the last letter | `beFont` makes the arrays for such texts one letter larger |
| `sceDmaWatch` | when a transfer takes too long it is paused, but the wait goes on for ever | nothing calls it |
| `htci_is_exec_hn_one` | whether a read of a host file still runs is answered the wrong way round | nothing calls it |
| `Lua_sd_OptionalArg` | too many parts or 1,024 characters run over their arrays | no script sends that much |
| `beNDMWStatusCtrlBaseEquip::assignEquipment` | a chip that raises nothing makes it read a name before the list | each of the 185 ability chips raises something |
| `beNDMWPanelObjectWaza::refresh` | the MP of a technique that is not there are read | every form has its first technique from level 1 |
| `beNDMWShopCtrl30::update`, the bank | a device is taken from an empty folder | what is worn can be neither sold nor put away |
| `beNDMWStatus`, the armour shop | an empty column among the first twelve becomes a core without a record | all 30 rows of `shopArmor` have the twelve filled |
| `beNDMWGameRam::joinPlayer` | the three first weapons go into the sockets without a look at form or skill. For the twelve digivolved forms the first is their legendary weapon, for skill 2,500 | one begins as one of the four, whose weapons ask for nothing |
| `beNDMWGameRam::findSpecies` | a name that is in no row counts as Agumon, without a word | the game writes only names of the table into a save |
| `beModelCtrl::onMessageText` | a sequence the model does not have is not tested, and its commands are read through a null pointer | the messages name what the models have, except in [the last fight](#fighting) |
| `beFont::layoutLines` | it moves six vertices for every character, though one without a picture in the font got none. With two or more of them it goes on behind the array and adds to whatever lies there | which of the disc's texts have such characters has not been gone through |

## Read without being set

In these places the program reads a variable nothing has set, when the case beside it comes. It then has what a register or the stack held before, so
**a compiler for another machine may give another result, or take the branch away.** The disc comes to none of them, except where it says so.

| Where | What is not set | When | Why the disc does not get there |
|---|---|---|---|
| `beFont::layoutLines` | the last line's width | a text without a single letter | **It does:** empty messages exist. Nothing is moved by what is read |
| `beFont::onMessage`, `SWITCH` | whether to show or hide | the message has none of the four words | all callers send one |
| `beCri::acquireVoice` | the voice to take | all voices of a kind are busy with more important sounds | not proven |
| `beModelCtrl::updateMapAI` | the zone, a pointer | an AI map with an empty zone | every map has entries in all four |
| `beModelCtrl::runMove`, `MOVEEX` | the kind of movement | the fourth letter of the name is not A, D or T | all have one of these |
| `beModelCtrl::runAiMap` | the point to walk to | the model's `aim` script sets none | models without the script are never told to walk |
| `MDLsetWorldPosTarget` | the point | the text is not of the form `V<x,y,z>` | the scripts write it so |
| `Lua_sd_OptionalArg` | the letter behind an empty last part | a message's text that ends in `/` | no script sends one |
| `beNDMWGameRam`, `FIGHTCALC` | the kind of calculation | a name that does not exist | only the code sends these |
| `beNDMWGameRam`, `P2ESKILLUP` | the band of the skill | a skill above 10,000 | a skill ends at 9,876 at the latest ([limits](techniques.md#skills)) |
| `beNDMWGameRam::findTechniqueRow` | the technique's row, in most of its callers | a hit by a technique the player does not have | a technique's number comes from the player's own list |
| `beNDMWLoadIntf2`, `ShowStarterName` | the row of the name | a beginner whose model is not among the 16 | all four are |
| `beNDMWLoadIntf2DegiState::drawStatusText` | the same | a save with an unknown model | the game writes none; an edited save can |
| `beNDMWLoadIntf2SelSlot::publishCursor` | the table of places | the card screen of the GameCube or Xbox | the console is always the PS2 |
| `beNDMWPanelWaza::updateRam` | the panel | a page other than the three | nothing sets another |
| the same function | label and waiting time | firing on the page of states, whose `fire` is empty | the button is not taken there |
| `beNDMWShopCtrl10::update` | the name of the value | a choice other than the seven | the step before takes only the seven |
| `beNDMWShopCtrlA2::update` | the opening sequence | more than nine booster packs | nine are the most one can have; an edited save can have more |
| `beNDMWShopTitle01::setup` | the title | a shop without a title of its own | only the ten with one open the window |

## What the game relies on

Not mistakes, but not written down in the code either. Without them it goes wrong in places that look right.

* **New memory is 0.** The pools clear what they give out: `igArenaMemoryPool::_defaultPoolOptionFlags` is `0xC`, "zero" and "lock", and the settings in the program leave it so. Many fields are never set. The rest of a new
  character's save block, for example, and the three other areas when a damaged file is replaced by an empty one (`beNDMWSaveIntf`, `REPLACE_WITH_EMPTY`) are only empty because of this.
* **Equal texts have equal addresses.** An `igStringRef` points into one table of all texts, and code compares the addresses, as in `beFont::setText` ([strings](../engine/lists-and-strings.md)).
* **A pointer may outlive its object.** `beNDMWLoadSavePlWork::_haveSaveData` holds no share of the card's data. `removeAccessPlayer` frees the data with its last player, and the address stays. The game does not read it again before
  it is set anew; code of one's own that looks at it must ask `_slotSaveData` first.
* **An answer may be missing.** `getInt(0)` and its like do not test whether an answer came. Many callers rely on somebody answering, such as all that ask `GAMERAM` for a player.

## Left over

What the program does and the American game does not need. A new version can leave it out.

| Where | What | |
|---|---|---|
| `userInstantiate` and `userRelease` of the game's classes, in 26 places | ask how many objects of the class there are and drop the number | counting changes nothing |
| `beSvReadMediaApi::update` | works out the sums of both copies once more after the check | not used |
| `beSvConnectCheck::start`, `update`, `report` | empty | nothing calls them: `beSaveUtil` uses the class's other functions |
| `beNDMWMcUtilCtrl`, the load and save screens | slots, texts and messages for GameCube and Xbox cards | `_kindHard` is always the PS2 |
| the name entry, `_langID` | the letters of Japan and Europe with their rules | the program of each country has one setting |
| `beNDMWLoadIntf2MakeChr` | fields for a name | the name screen has its own |
| `beNDMWLogo::_errTarget` | the slot of the faulty card | nothing reads it |
| `beSaveApi`, `APIRES_ANOTHER` | a result the screens provide for | nothing gives it |
| `beNDMWLoadCtrl2CommonIntf::_intfStat`, 2 | a state between running and ended | nothing sets it |
| the window for an amount of bits, `EDITBIT_UNUSED` | a fourth purpose with places of its own | nothing asks for it |
| `beNDMWGameRam`, `LUCKRITSU` and the speed after Freeze | worked out, see above | nothing reads them |
| `P2ESTUNTIME`, whether the hit was critical | sent along | not used |
| `P2PKOUKAMAGIC`, Cure | reads the player's skill | not used |
| `MsgBox`, `beModelCtrlMSGBOX`, `DEMO_MES_MSGBOX` | messages for the developers | show nothing |
| `beMemory` | a display of the memory | does nothing in this version |
| `beCriVolume`, `UP` and `DOWN` | two kinds of fade | nothing uses them |
| `beNDMWMdlPlayer::updateControl` | asks again whether the panel is closed, in a branch where it is | no effect |
