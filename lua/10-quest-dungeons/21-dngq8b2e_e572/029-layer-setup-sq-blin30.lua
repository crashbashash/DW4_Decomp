-- first.lua
-- Runs when the stage begins: fades the picture in from dark, starts the dungeon's background sound and the quest
-- music, lets the players walk in and stand, and makes all layers of the display visible.
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("SOUND", nil, -1, "PLAY", "QS_THEME")
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
