-- first.lua
-- Runs when the stage begins: starts the dungeon music, lets the players walk in (or arrive by the transfer entrance
-- at entrance 7) and fades the picture in. It also sets up the variables and position tables for putting players back
-- after a fall.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "DG_TOWER")
-- Entrance 7 is the arrival by transfer; at every other entrance the players walk in for a moment and then stand.
if be:PLAYERgetPos() == 7 then
    funcStageIn("trans")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
end
-- g_fall0 to g_fall3, one for each of players 1 to 4: has he fallen into a pit? 0 is no. The fall areas matt02.lua to
-- matt04.lua deal with the falls.
g_fall0 = 0
g_fall1 = 0
g_fall2 = 0
g_fall3 = 0
-- The return point in use, 21 to 26: fallen players come back there. It begins with 21; the areas matt05.lua to
-- matt10.lua change it to 21, 22 and so on up to 26 when a player steps on them.
g_fallPos = 21
-- One table for each return point, with the same number. Each holds four entries, place and direction, one for each
-- player.
g_posTbl21 = {"V<-85,100,-195>/V<0,90,0>", "V<-85,100,-185>/V<0,90,0>", "V<-85,100,-175>/V<0,90,0>", "V<-85,100,-165>/V<0,90,0>"}
g_posTbl22 = {"V<85,100,-195>/V<0,-90,0>", "V<85,100,-185>/V<0,-90,0>", "V<85,100,-175>/V<0,-90,0>", "V<85,100,-165>/V<0,-90,0>"}
g_posTbl23 = {"V<-85,100,205>/V<0,90,0>", "V<-85,100,215>/V<0,90,0>", "V<-85,100,225>/V<0,90,0>", "V<-85,100,235>/V<0,90,0>"}
g_posTbl24 = {"V<85,100,205>/V<0,-90,0>", "V<85,100,215>/V<0,-90,0>", "V<85,100,225>/V<0,-90,0>", "V<85,100,235>/V<0,-90,0>"}
g_posTbl25 = {"V<40,100,5>/V<0,-90,0>", "V<40,100,15>/V<0,-90,0>", "V<40,100,25>/V<0,-90,0>", "V<40,100,35>/V<0,-90,0>"}
g_posTbl26 = {"V<-80,100,5>/V<0,-90,0>", "V<-80,100,15>/V<0,-90,0>", "V<-80,100,25>/V<0,-90,0>", "V<-80,100,35>/V<0,-90,0>"}
-- SWITCHCTRL ALLON shows every prepared part of the stage's picture; it takes no value. Which parts this stage has is
-- not known.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
-- Takes the loading picture away and makes all layers visible; then the dark cover i_fadewn01 fades out.
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
