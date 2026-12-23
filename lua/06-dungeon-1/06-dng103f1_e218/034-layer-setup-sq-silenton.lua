-- start.lua
-- Runs when the stage's files are loaded: places the players, doors, buttons, traps, barriers and recorders and
-- starts the box groups not yet finished. Opened doors and pressed buttons are restored from the flags, and the floor
-- map if a recorder has shown it. If counter 2 is not 103, flags 100 to 299 still belong to another dungeon or quest
-- and are cleared first.
local local_0
funcStartLayerSet()
-- Changes the colours of two of the stage's lights, only if the light setting in the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,0.9,1.0>/V<1.0,0.9,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.2,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- Counter 2 remembers which dungeon or quest flags 100 to 299 belong to; 103 is the number used here.
local local_1 = 103
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
end
-- The eight doors. 0 and 3 to 6 open when enemy groups are beaten, 1 and 2 by g_dbutton1, 7 by the two g_dbutton2.
be:sd("MODELCTRL", "g_dtdoor", 0, "GENERATE", "V<-380,35,-120>/V<0,90,0>")
be:sd("MODELCTRL", "g_dtdoor", 1, "GENERATE", "V<-160,10,-60>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 2, "GENERATE", "V<-160,10,-220>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 3, "GENERATE", "V<380,35,-120>/V<0,90,0>")
be:sd("MODELCTRL", "g_dtdoor", 4, "GENERATE", "V<160,10,-60>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 5, "GENERATE", "V<100,10,-120>/V<0,90,0>")
be:sd("MODELCTRL", "g_dtdoor", 6, "GENERATE", "V<160,10,-220>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 7, "GENERATE", "V<-300,10,-360>/V<0,90,0>")
-- Damage floors; the areas matt01 and matt02 switch them on while a player is there.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-80,10,60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<80,10,60>/V<0,-90,0>")
-- Both of these must be on at the same time to open door 7.
be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<-270,10,-370>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<-270,10,-430>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-160,10,-120>/V<0,0,0>")
-- A barrier between doors 1 and 2, near g_dbutton1: three parts w1 to w3 in a row between two parts p that face each
-- other. How w1 to w3 differ is not known.
be:sd("MODELCTRL", "g_dbarrierw3", 0, "GENERATE", "V<-129,10,-160>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw2", 0, "GENERATE", "V<-191,10,-160>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw1", 0, "GENERATE", "V<-160,10,-160>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierp", 0, "GENERATE", "V<-205,10,-160>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierp", 1, "GENERATE", "V<-115,10,-160>/V<0,180,0>")
-- Arrow shooters; the areas matt03 to matt05 switch them on while a player is there.
be:sd("MODELCTRL", "g_darrowshotter", 0, "GENERATE", "V<-45,10,420>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 1, "GENERATE", "V<-160,10,355>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 2, "GENERATE", "V<160,10,355>/V<0,0,0>")
-- The recorders: talking to one shows the map of this floor.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<0,10,-160>/V<0,45,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<-125,10,395>/V<0,0,0>")
-- Flags 113 to 120 are set when box groups 1 to 8 are finished, so those boxes are not put out again.
for flagNo = 1, 8 do
    if be:FLGisOn(flagNo + 112) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", flagNo))
    end
end
-- The sign on each closed door: SQ_CLEAR means beat the enemies, SQ_BUTTON means find the button.
be:sd("MODELCTRL", "g_dtdoor", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 1, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 2, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 6, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 7, "SQ_BUTTON")
-- Flag 121: g_dbutton1 has been pressed. Then doors 1 and 2 are open from the start and their invisible walls gone.
if be:FLGisOn(121) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dtdoor", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Flag 122: both g_dbutton2 were on together. Then they stay on and door 7 is open.
if be:FLGisOn(122) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_dtdoor", 7, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Flag 103: enemy group 4 is finished, door 0 stays open.
if be:FLGisOn(103) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flag 107: enemy group 8 is finished, door 3 stays open.
if be:FLGisOn(107) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 109: enemy group 10, the second wave, is finished; doors 4, 5 and 6 stay open.
if be:FLGisOn(109) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
else
    -- Second wave not beaten: forget that the first (group 9) was, so that the fight begins again with group 9.
    be:FLGset(108, 0)
end
-- The barriers are switched on at every visit, whatever the flags say.
be:sd("MODELCTRL", "g_dbarrierw1", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierw2", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierw3", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierp", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierp", 1, "SQ_POWERON")
-- The picture starts black; first.lua brings it up.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 291: a recorder has shown the map of this floor. The map and a marker for each player are then put up again.
if be:FLGisOn(291) == 1 then
    if be:MDLisLive("j_map103f1", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map103f1", 0, "GENERATE", "SQ_OPEN")
    end
    local local_2
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
