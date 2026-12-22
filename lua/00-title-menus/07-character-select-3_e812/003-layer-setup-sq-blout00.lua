-- start.lua
-- Runs when the stage's files are loaded: switches the players' input off, starts the music RM_NSHOP and puts up the
-- dark screen that the stage's opening then fades from.
funcStartLayerSet()
be:sd("SOUND", nil, -1, "PLAY", "RM_NSHOP")
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
