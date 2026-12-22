-- first.lua
-- Runs when the stage begins: sets the players' status, starts the dungeon ambience and the quest music, fades the
-- picture in while the players walk in, and makes the display layers visible.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("SOUND", nil, -1, "PLAY", "QS_THEME")
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
