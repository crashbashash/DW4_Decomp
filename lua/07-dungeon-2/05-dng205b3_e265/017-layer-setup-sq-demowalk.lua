-- first.lua
-- Runs when the stage begins, after start.lua has built it. Starts the sounds, clears the notes on who stands in
-- quicksand or has fallen, sets the places where fallen players return, and brings the party in, by teleport or on
-- foot, while the picture grows light.
local local_0
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("SOUND", nil, -1, "PLAY", "DG_CAVE2")
-- Who stands in the small (S), medium (M) and large (L) areas of the quicksand; the matt scripts keep these up to
-- date.
g_matRideS0 = 0
g_matRideS1 = 0
g_matRideS2 = 0
g_matRideS3 = 0
g_matRideM0 = 0
g_matRideM1 = 0
g_matRideM2 = 0
g_matRideM3 = 0
g_matRideL0 = 0
g_matRideL1 = 0
g_matRideL2 = 0
g_matRideL3 = 0
-- g_fall0 to g_fall3: which of players 1 to 4 have fallen into a pit.
g_fall0 = 0
g_fall1 = 0
g_fall2 = 0
g_fall3 = 0
-- Number of the table with the places of return: 51 stands for g_posTbl51, which holds until something chooses
-- another.
g_fallPos = 51
-- Three spots of the stage to return to, each with a place and direction for players 1 to 4.
g_posTbl51 = {"V<-225,35,-195>/V<0,0,0>", "V<-215,35,-195>/V<0,0,0>", "V<-225,35,-205>/V<0,0,0>", "V<-215,35,-205>/V<0,0,0>"}
g_posTbl52 = {"V<105,35,-195>/V<0,0,0>", "V<95,35,-195>/V<0,0,0>", "V<105,35,-205>/V<0,0,0>", "V<95,35,-205>/V<0,0,0>"}
g_posTbl53 = {"V<-105,15,685>/V<0,0,0>", "V<-105,15,675>/V<0,0,0>", "V<-115,10,685>/V<0,0,0>", "V<-115,10,675>/V<0,0,0>"}
-- Entrance 1: the party appears by teleport; start.lua has hidden the players until now. Otherwise they walk in.
if be:PLAYERgetPos() == 1 then
    funcStageIn("trans")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            -- One second later: from now on the player's attacks get slower and slower, until a healing place sends
            -- CLEARMETAL.
            be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SETMETAL", 60)
        end
    end
end
-- Shows the prepared parts of the stage's picture.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
-- The dark picture that start.lua put up grows light within half a second.
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
