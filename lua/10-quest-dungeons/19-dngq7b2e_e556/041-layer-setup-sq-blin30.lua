-- first.lua
-- Begins the stage: starts the sounds, lightens the picture, lets the players walk in, and brings up the quest's
-- number display with the value of counter 3.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("SOUND", nil, -1, "PLAY", "QS_THEME")
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
be:sd("MODELCTRL", "i_questnm1", 0, "GENERATE", "V<-292,208,0>/SQ_OPEN", 180)
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
