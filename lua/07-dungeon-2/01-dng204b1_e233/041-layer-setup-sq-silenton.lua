-- start.lua
-- Sets up the stage once its files are loaded: places players, doors, buttons, traps, boxes, recorders and the dark
-- tower, and restores what the flags say is done, such as doors already opened. Flags 100 to 299 are cleared first if
-- counter 2 is not yet 204, that is, if the party comes from another dungeon or quest.
local local_0
funcStartLayerSet()
-- The light mode is a setting of the options; any value but 0 gets these two light colours.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.1,1.1,0.9>/V<1.1,1.1,0.9>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.23,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- 204 is this dungeon's number in counter 2. Another number there means flags 100 to 299 still belong to another
-- dungeon or quest.
local local_1 = 204
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
end
-- The two buttons that open door 4 when both are on.
be:sd("MODELCTRL", "g_dwbutton2", 0, "GENERATE", "V<-95,40,-195>/V<0,180,0>")
be:sd("MODELCTRL", "g_dwbutton2", 1, "GENERATE", "V<-25,40,-195>/V<0,180,0>")
-- Traps: five damage floors and an arrow shooter. matt01 to matt04 switch them on while a player is near.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-280,40,-100>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<-240,40,-100>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<120,40,-100>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<160,40,-100>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<380,40,-565>/V<0,-90,0>")
-- Buttons 2 and 3 together open door 3. Hitting them also starts enemy groups 4 and 6.
be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-375,40,180>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<255,40,180>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 0, "GENERATE", "V<20,40,-585>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 0, "GENERATE", "V<-85,40,-125>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 1, "GENERATE", "V<-35,40,-125>/V<0,0,0>")
-- The nine doors, 0 to 8. The invisible wall in each has a number one higher: doorwall01 belongs to door 0.
be:sd("MODELCTRL", "g_d2door", 0, "GENERATE", "V<-60,40,400>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 1, "GENERATE", "V<-120,40,180>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 2, "GENERATE", "V<0,40,180>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 3, "GENERATE", "V<-60,40,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 4, "GENERATE", "V<-60,40,-200>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 5, "GENERATE", "V<-160,40,-100>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 6, "GENERATE", "V<40,40,-100>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 7, "GENERATE", "V<300,40,-200>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 8, "GENERATE", "V<380,40,-720>/V<0,0,0>")
-- Two dungeon recorders; talking to one brings up the map of this block.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<380,40,-815>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<-415,40,-100>/V<0,90,0>")
-- Flags 114 to 121: box groups 1 to 8 finished. Only groups not yet finished are put out.
for flagNo = 1, 8 do
    if be:FLGisOn(flagNo + 113) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", flagNo))
    end
end
-- Flag 127: the dark tower is destroyed. While it stands, enemy groups 7, 12, 13 and 14 start again whenever they are
-- finished.
if be:FLGisOn(127) ~= 1 then
    be:sd("MODELCTRL", "g_d2dktower", 0, "GENERATE", "V<-60,40,-300>/V<0,0,0>")
end
-- The sign on each closed door: SQ_BUTTON means find the buttons, SQ_CLEAR means beat the enemies.
be:sd("MODELCTRL", "g_d2door", 0, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 3, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 4, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 5, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 6, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 7, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 8, "SQ_CLEAR")
-- The buttons for door 0. Somebody playing alone gets g_dbutton1, which stays on once hit, so he can hit one after
-- the other.
if be:SYSgetPlayerNinzu() == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-100,40,420>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-20,40,420>/V<0,0,0>")
    -- Flags 122 and 123: button 0 and button 1 of door 0 are on. SQ_POWERON makes a button ready, SQ_SILENTON shows
    -- it already on.
    if be:FLGisOn(122) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    end
    if be:FLGisOn(123) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    end
else
    -- Several players get g_dbutton2, which goes off again and clears its flag unless the other one is on too.
    be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<-100,40,420>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<-20,40,420>/V<0,0,0>")
    if be:FLGisOn(122) ~= 1 or be:FLGisOn(123) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON")
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
    end
end
-- Both buttons were hit earlier: door 0 is open from the start and its invisible wall is gone.
if be:FLGisOn(122) == 1 and be:FLGisOn(123) == 1 then
    be:sd("MODELCTRL", "g_d2door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flags 124 and 125: button 2 and button 3 are on. With both, door 3 is open.
if be:FLGisOn(124) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
end
if be:FLGisOn(125) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON")
end
if be:FLGisOn(124) == 1 and be:FLGisOn(125) == 1 then
    be:sd("MODELCTRL", "g_d2door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 126: both g_dwbutton2 buttons were on together, so door 4 is open.
if be:FLGisOn(126) == 1 then
    be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_d2door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Flag 101: enemy group 2 finished, which opened doors 1 and 2.
if be:FLGisOn(101) == 1 then
    be:sd("MODELCTRL", "g_d2door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d2door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Flags 106, 111, 112, 113: enemy groups 7, 12, 13 and 14 finished. Only all four together open doors 5 and 6.
if be:FLGisOn(106) + be:FLGisOn(111) + be:FLGisOn(112) + be:FLGisOn(113) == 4 then
    be:sd("MODELCTRL", "g_d2door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d2door", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
end
-- Flag 108: enemy group 9 finished, which opened door 7.
if be:FLGisOn(108) == 1 then
    be:sd("MODELCTRL", "g_d2door", 7, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
else
    -- Flag 107: group 8, the wave before group 9, is finished. Cleared while group 9 is not beaten, so the fight
    -- begins again with group 8.
    be:FLGset(107, 0)
end
-- Flag 110: enemy group 11 finished, which opened door 8.
if be:FLGisOn(110) == 1 then
    be:sd("MODELCTRL", "g_d2door", 8, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
end
-- The picture starts dark.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 291: the map of this block was obtained from a recorder. It is shown again, with a cursor for each player.
if be:FLGisOn(291) == 1 then
    if be:MDLisLive("j_map204b1", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map204b1", 0, "GENERATE", "SQ_OPEN")
    end
    local local_2
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
