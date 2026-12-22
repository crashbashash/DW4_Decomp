-- first.lua
-- Runs when the stage begins: starts the dungeon music, lets the players walk in (or arrive by the transfer entrance
-- at entrance 7) and fades the picture in. It also sets up the variables and position tables for putting players back
-- after a fall.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "DG_TOWER")
if be:PLAYERgetPos() == 7 then
    funcStageIn("trans")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
end
g_fall0 = 0
g_fall1 = 0
g_fall2 = 0
g_fall3 = 0
g_fallPos = 21
g_posTbl21 = {"V<-85,100,-195>/V<0,90,0>", "V<-85,100,-185>/V<0,90,0>", "V<-85,100,-175>/V<0,90,0>", "V<-85,100,-165>/V<0,90,0>"}
g_posTbl22 = {"V<85,100,-195>/V<0,-90,0>", "V<85,100,-185>/V<0,-90,0>", "V<85,100,-175>/V<0,-90,0>", "V<85,100,-165>/V<0,-90,0>"}
g_posTbl23 = {"V<-85,100,205>/V<0,90,0>", "V<-85,100,215>/V<0,90,0>", "V<-85,100,225>/V<0,90,0>", "V<-85,100,235>/V<0,90,0>"}
g_posTbl24 = {"V<85,100,205>/V<0,-90,0>", "V<85,100,215>/V<0,-90,0>", "V<85,100,225>/V<0,-90,0>", "V<85,100,235>/V<0,-90,0>"}
g_posTbl25 = {"V<40,100,5>/V<0,-90,0>", "V<40,100,15>/V<0,-90,0>", "V<40,100,25>/V<0,-90,0>", "V<40,100,35>/V<0,-90,0>"}
g_posTbl26 = {"V<-80,100,5>/V<0,-90,0>", "V<-80,100,15>/V<0,-90,0>", "V<-80,100,25>/V<0,-90,0>", "V<-80,100,35>/V<0,-90,0>"}
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
