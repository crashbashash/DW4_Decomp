-- start.lua
-- Builds block 1 of the dungeon when its files are loaded: places players, doors, the door button, two recorders
-- (talking to one shows the map) and the box groups not yet finished. Doors opened earlier stand open again by flags
-- 100, 105, 106 and 116. If the party comes from another dungeon or quest, flags 100 to 299 are cleared first.
local local_0
funcStartLayerSet()
-- Sets the colours of the stage's two lights, unless the light setting in the options is 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.9,1.0,0.9>/V<1.0,0.9,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.18,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- 411 is this dungeon's number. Counter 2 remembers which dungeon flags 100 to 299 belong to; if it is another one,
-- they are all cleared.
local local_1 = 411
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
end
-- Doors 0 to 5. Each has an invisible wall, doorwall01 to doorwall06, which blocks the way until the door is open.
be:sd("MODELCTRL", "g_d4door", 0, "GENERATE", "V<-80,40,240>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 1, "GENERATE", "V<200,40,-240>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 2, "GENERATE", "V<240,40,-120>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 3, "GENERATE", "V<200,40,80>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 4, "GENERATE", "V<200,40,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 5, "GENERATE", "V<140,40,300>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<200,40,60>/V<0,0,0>")
-- Flag 188: a player has already been in the area of matt01.lua, which takes these five g_dcap objects away. Until
-- then they are put out again.
if be:FLGisOn(188) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<40,30,-340>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<80,30,-340>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<120,30,-340>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<80,30,-300>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<120,30,-300>/V<0,0,0>")
end
-- The two recorders. Talking to one shows the map of this floor and sets flag 291.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<205,40,-335>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<275,40,65>/V<0,0,0>")
-- Flags 107 to 115 say that box groups 1 to 9 are finished; only the others are put out.
for flagNo = 1, 9 do
    if be:FLGisOn(flagNo + 106) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", flagNo))
    end
end
-- The sign on each closed door: SQ_CLEAR means beat the enemies, SQ_BUTTON means find the button.
be:sd("MODELCTRL", "g_d4door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 3, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 4, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 5, "SQ_CLEAR")
-- Flag 116: the button has been hit. Then it is on already and doors 3 and 4 are open; otherwise it waits to be hit.
if be:FLGisOn(116) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Flag 100: enemy group 1 is finished, so door 0 is open.
if be:FLGisOn(100) == 1 then
    be:sd("MODELCTRL", "g_d4door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flag 105: enemy group 6 is finished, so doors 1 and 2 are open.
if be:FLGisOn(105) == 1 then
    be:sd("MODELCTRL", "g_d4door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Flag 106: enemy group 7 is finished, so door 5 is open.
if be:FLGisOn(106) == 1 then
    be:sd("MODELCTRL", "g_d4door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- The picture stays dark until first.lua lights it up.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 291: the map has been shown by a recorder. Then the map and a marker for each player are there from the start.
if be:FLGisOn(291) == 1 then
    if be:MDLisLive("j_map411b1", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map411b1", 0, "GENERATE", "SQ_OPEN")
    end
    local local_2
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
