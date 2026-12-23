-- first.lua
-- Runs when the stage begins, after its files are loaded: opens the players' status panels, starts the dungeon music,
-- lets the players walk in, shows the display layers and fades the picture in. Also marks every player as not fallen
-- and fills the tables of places where the party returns after a fall.

-- Opens the status panels and then lets the pads work.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "DG_TOWER")
be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
-- One variable for each player that keeps whether he has fallen into a pit; 0 is not fallen.
g_fall0 = 0
g_fall1 = 0
g_fall2 = 0
g_fall3 = 0
-- The return place if everybody falls: the number of one of the tables below. matt12.lua to matt15.lua change it to
-- 35, 36, 37 or 38 when a player reaches their area.
g_fallPos = 35
-- Each table has one place and direction for each of the four players.
g_posTbl35 = {"V<-130,100,520>/V<0,-90,0>", "V<-150,100,520>/V<0,-90,0>", "V<-140,100,530>/V<0,-90,0>", "V<-140,100,510>/V<0,-90,0>"}
g_posTbl36 = {"V<135,100,480>/V<0,90,0>", "V<155,100,480>/V<0,90,0>", "V<145,100,490>/V<0,90,0>", "V<145,100,470>/V<0,90,0>"}
g_posTbl37 = {"V<-15,100,-150>/V<0,0,0>", "V<-5,100,-150>/V<0,0,0>", "V<5,100,-150>/V<0,0,0>", "V<15,100,-150>/V<0,0,0>"}
g_posTbl38 = {"V<-15,100,120>/V<0,0,0>", "V<-5,100,120>/V<0,0,0>", "V<5,100,120>/V<0,0,0>", "V<15,100,120>/V<0,0,0>"}
-- Shows every one of the prepared parts of the stage's picture that can be shown or hidden. ALLON takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
