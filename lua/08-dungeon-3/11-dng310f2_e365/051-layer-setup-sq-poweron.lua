-- start.lua
-- Sets up the stage once its files are loaded: light, players, barriers, buttons, doors, traps, the moving cell,
-- recorders and boxes. Flags 133, 134, 136 and 143 to 148 restore what was already opened, switched or moved; flag
-- 292 (the map has been shown) brings up the map again.
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,0.9,1.0>/V<1.0,0.9,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.2,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- Entrance 12 is the one where first.lua plays the 'trans' entrance, so the players are hidden until they appear.
if be:PLAYERgetPos() == 12 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The energy barriers: g_dbarrierp are the pieces at both ends, g_dbarrierw1 to w5 the parts between them. All are
-- off until SQ_POWERON.
be:sd("MODELCTRL", "g_dbarrierp", 0, "GENERATE", "V<0,40,-545>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierp", 1, "GENERATE", "V<0,40,-485>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbarrierp", 2, "GENERATE", "V<-85,40,-480>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierp", 3, "GENERATE", "V<-5,40,-480>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbarrierp", 4, "GENERATE", "V<5,40,-480>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierp", 5, "GENERATE", "V<85,40,-480>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbarrierp", 6, "GENERATE", "V<0,40,-475>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierp", 7, "GENERATE", "V<0,40,-415>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbarrierp", 8, "GENERATE", "V<-375,40,-105>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierp", 9, "GENERATE", "V<-375,40,-15>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbarrierp", 10, "GENERATE", "V<-345,40,-105>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierp", 11, "GENERATE", "V<-345,40,-15>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbarrierw1", 0, "GENERATE", "V<-375,40,-60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierw1", 1, "GENERATE", "V<-345,40,-60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierw2", 0, "GENERATE", "V<-71,40,-480>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw2", 1, "GENERATE", "V<19,40,-480>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw2", 2, "GENERATE", "V<-375,40,-91>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierw2", 3, "GENERATE", "V<-345,40,-91>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierw3", 0, "GENERATE", "V<-19,40,-480>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw3", 1, "GENERATE", "V<71,40,-480>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw3", 2, "GENERATE", "V<-375,40,-29>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierw3", 3, "GENERATE", "V<-345,40,-29>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierw4", 0, "GENERATE", "V<-45,40,-480>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw4", 1, "GENERATE", "V<45,40,-480>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw5", 0, "GENERATE", "V<0,40,-515>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierw5", 1, "GENERATE", "V<0,40,-445>/V<0,-90,0>")
-- The four buttons; each switches off one barrier when hit.
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-15,40,-465>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<15,40,-495>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-330,40,-60>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<-390,40,-60>/V<0,0,0>")
-- Traps: the fire floor and the rolling laser with its base. Areas matt01 and matt02 switch them.
be:sd("MODELCTRL", "g_dfirefloor", 0, "GENERATE", "V<-200,40,345>/V<0,0,0>")
be:sd("MODELCTRL", "g_drolllaser", 0, "GENERATE", "V<0,40,180>/V<0,0,0>")
be:sd("MODELCTRL", "g_drolllsbase", 0, "GENERATE", "V<0,40,180>/V<0,0,0>")
-- Doors 0 and 1 are opened by buttons 3 and 2; door 2 by beating enemy group 3, doors 3 and 4 by group 4, door 5 by
-- group 6.
be:sd("MODELCTRL", "g_dtdoor", 0, "GENERATE", "V<-360,40,-120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 1, "GENERATE", "V<-360,40,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 2, "GENERATE", "V<0,40,320>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 3, "GENERATE", "V<240,65,160>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 4, "GENERATE", "V<400,65,160>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 5, "GENERATE", "V<300,40,-100>/V<0,90,0>")
-- The pad for the Gate Disk; it has no power until enemy group 3 is beaten.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<0,40,380>/V<0,0,0>")
-- The moving cell, a floor that carries the players (matt04, matg09).
be:sd("MODELCTRL", "g_d3movecell1", 0, "GENERATE", "V<0,40,-200>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3movecell1w", 0, "GENERATE", "V<0,40,-200>/V<0,0,0>")
-- Three dungeon recorders; talking to one shows the map.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<15,40,-465>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<35,40,-15>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 2, "GENERATE", "V<400,40,60>/V<0,0,0>")
-- Flag 143: box group 1 is finished, so this box does not come again.
if be:FLGisOn(143) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GBOX-01")
end
-- The sign on each closed door: SQ_BUTTON, a button opens it; SQ_CLEAR, the enemies must be beaten.
be:sd("MODELCTRL", "g_dtdoor", 0, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 1, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_CLEAR")
-- Flag 133: enemy group 3 is beaten. Door 2 is open and the Gate Disk pad has power; g_security tells the pad's
-- script so.
if be:FLGisOn(133) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
    g_security = 1
end
-- Flag 134: enemy group 4 is beaten, doors 3 and 4 are open.
if be:FLGisOn(134) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Flag 136: enemy group 6 is beaten, door 5 is open.
if be:FLGisOn(136) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Flag 144: button 0 was hit. Until then its barrier is on; afterwards the invisible wall there is passable.
if be:FLGisOn(144) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw2", 1, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw3", 1, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw4", 1, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 4, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 5, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "barrierwall03", 0, "OFFHIT")
end
-- Flag 145: the same for button 1 and its barrier.
if be:FLGisOn(145) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw2", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw3", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw4", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 2, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 3, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "barrierwall02", 0, "OFFHIT")
end
-- Flag 146: button 2 was hit; its barrier is off and door 1 is open.
if be:FLGisOn(146) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw1", 1, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw2", 3, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw3", 3, "SQ_POWERON")
    -- End pieces 2 and 3 belong to button 1's barrier. By their places this one's are 10 and 11, which are never
    -- switched on here; probably a slip of the developers.
    be:sd("MODELCTRL", "g_dbarrierp", 2, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 3, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "barrierwall06", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
end
-- Flag 147: button 3 was hit; its barrier is off and door 0 is open.
if be:FLGisOn(147) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw1", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw2", 2, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw3", 2, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 8, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 9, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "barrierwall05", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flag 148: the moving cell has been moved to its other end. While it is off, the invisible wall cell01right is
-- passable; while it is on, cell01left is.
if be:FLGisOn(148) ~= 1 then
    be:sd("HITLANDMODEL", "cell01right", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_d3movecell1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d3movecell1w", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "cell01left", 0, "OFFHIT")
end
-- These two barriers have no button and are on at every visit.
be:sd("MODELCTRL", "g_dbarrierw5", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierp", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierp", 1, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierw5", 1, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierp", 6, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierp", 7, "SQ_POWERON")
-- The picture starts dark.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 292: the map of this floor has been shown. The map and a cursor for each player are put on the scene list; no
-- DMrun follows here.
if be:FLGisOn(292) == 1 then
    if be:MDLisLive("j_map310f2", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map310f2", 0, "GENERATE", "SQ_OPEN")
    end
    local local_0
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
