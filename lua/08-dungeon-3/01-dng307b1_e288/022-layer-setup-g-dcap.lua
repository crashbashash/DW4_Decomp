-- start.lua
-- Runs when the stage's files are loaded, before the stage begins. Places the players, damage floor, door, recorder,
-- boxes and breakable wall as the flags of earlier visits say, and shows the map again if the dungeon recorder has
-- already been used (flag 291). When the party comes from another dungeon, flags 100 to 299 are cleared first.
local local_0
funcStartLayerSet()
-- Light mode is a setting of the options; when it is not 0, two lights of the stage get other colours.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,1.05>/V<1.0,1.1,1.05>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.25,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- Counter 2 remembers which dungeon flags 100 to 299 belong to; 307 is this one. Another value: the flags are old and
-- are cleared.
local local_1 = 307
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
end
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<220,40,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<-40,40,-240>/V<0,90,0>")
-- Flag 113: the breakable wall has been destroyed. Until then the seven g_dcap objects, flat lids, hide the room
-- behind it.
if be:FLGisOn(113) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-60,30,-560>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<-20,30,-600>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<20,30,-600>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-20,30,-560>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<20,30,-560>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<-20,30,-520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<20,30,-520>/V<0,0,0>")
end
-- The dungeon recorder: hitting it to talk shows the map and sets flag 291.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<220,40,-80>/V<0,0,0>")
-- Flag 102: enemy group 3 is finished. Box group 1 starts that group, so until it is beaten flag 109 is cleared and
-- this box stands here again.
if be:FLGisOn(102) ~= 1 then
    be:FLGset(109, 0)
end
-- Flags 109 to 112: box groups 1 to 4 are finished. Only groups whose flag is off are set up.
for flagNo = 1, 4 do
    if be:FLGisOn(flagNo + 108) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", flagNo))
    end
end
-- The breakable wall, unless it was destroyed earlier (flag 113).
if be:FLGisOn(113) ~= 1 then
    be:sd("MODELCTRL", "g_d3bkwall", 0, "GENERATE", "V<-60,40,-545>/V<0,0,0>")
    -- The wall is shown without its two ends.
    be:sd("MODELCTRL", "g_d3bkwall", 0, "SQ_CUTBOTH")
end
-- The sign on the closed door that says the enemies must be beaten; enemy group 7 opens it.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_CLEAR")
-- Flag 106: enemy group 7 is finished. The door is open at once and the invisible wall in it can be passed.
if be:FLGisOn(106) == 1 then
    be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- The picture stays black until first.lua fades it in.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 291: the recorder has shown the map of this floor. The map comes back, with a cursor for each player.
if be:FLGisOn(291) == 1 then
    if be:MDLisLive("j_map307b1", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map307b1", 0, "GENERATE", "SQ_OPEN")
    end
    local local_2
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
