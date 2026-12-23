-- start.lua
-- Sets up the stage once its files are loaded: places players, doors, buttons, traps and boxes, and restores from the
-- stage's flags which doors are open, which buttons are on and which boxes are gone. Flags 100 to 299 are cleared
-- first when the players come from another dungeon. The picture stays dark until first.lua fades it in.
local local_0
funcStartLayerSet()
-- Light colours, set only when the light setting of the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,0.9,1.0>/V<1.0,0.9,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.2,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- 206 is this dungeon's number. Counter 2 remembers which dungeon flags 100 to 299 belong to; if it is another one,
-- they are cleared.
local local_1 = 206
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
end
-- The two wall buttons: button 0 opens door 8, button 1 opens door 16.
be:sd("MODELCTRL", "g_dwbutton1", 0, "GENERATE", "V<385,10,-265>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dwbutton1", 1, "GENERATE", "V<-235,10,45>/V<0,180,0>")
-- g_dtwbase and g_dbasewall stand in pairs at the same four places, with a pot at each. What they look like is not
-- known.
be:sd("MODELCTRL", "g_dtwbase", 0, "GENERATE", "V<-160,10,140>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtwbase", 1, "GENERATE", "V<-80,10,140>/V<0,270,0>")
be:sd("MODELCTRL", "g_dtwbase", 2, "GENERATE", "V<-360,10,-260>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtwbase", 3, "GENERATE", "V<-280,10,-260>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbasewall", 0, "GENERATE", "V<-160,10,140>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbasewall", 1, "GENERATE", "V<-80,10,140>/V<0,270,0>")
be:sd("MODELCTRL", "g_dbasewall", 2, "GENERATE", "V<-360,10,-260>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbasewall", 3, "GENERATE", "V<-280,10,-260>/V<0,-90,0>")
-- The 19 doors, all placed shut. The invisible wall in door n is doorwall n+1, so door 0 has doorwall01.
be:sd("MODELCTRL", "g_dtdoor", 0, "GENERATE", "V<-20,10,220>/V<0,90,0>")
be:sd("MODELCTRL", "g_dtdoor", 1, "GENERATE", "V<20,10,220>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dtdoor", 2, "GENERATE", "V<-20,10,-100>/V<0,90,0>")
be:sd("MODELCTRL", "g_dtdoor", 3, "GENERATE", "V<20,10,-100>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dtdoor", 4, "GENERATE", "V<100,35,-300>/V<0,90,0>")
be:sd("MODELCTRL", "g_dtdoor", 5, "GENERATE", "V<300,35,-300>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dtdoor", 6, "GENERATE", "V<240,10,-40>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 7, "GENERATE", "V<240,10,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 8, "GENERATE", "V<400,10,-220>/V<0,90,0>")
be:sd("MODELCTRL", "g_dtdoor", 9, "GENERATE", "V<240,10,-80>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 10, "GENERATE", "V<140,35,220>/V<0,90,0>")
be:sd("MODELCTRL", "g_dtdoor", 11, "GENERATE", "V<-160,10,280>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 12, "GENERATE", "V<-120,10,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 13, "GENERATE", "V<-240,10,-40>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 14, "GENERATE", "V<-240,10,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 15, "GENERATE", "V<-280,35,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 16, "GENERATE", "V<-260,10,20>/V<0,90,0>")
be:sd("MODELCTRL", "g_dtdoor", 17, "GENERATE", "V<-160,35,-360>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtdoor", 18, "GENERATE", "V<-160,35,-120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 0, "GENERATE", "V<-165,10,135>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 1, "GENERATE", "V<-75,10,135>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 2, "GENERATE", "V<-365,10,-265>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 3, "GENERATE", "V<-275,10,-265>/V<0,0,0>")
-- Laser guns; the areas matt01, matt03 and matt06 to matt08 switch them on while a player is there.
be:sd("MODELCTRL", "g_dlasergun", 0, "GENERATE", "V<135,10,335>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 1, "GENERATE", "V<165,10,335>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 2, "GENERATE", "V<-15,10,-25>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 3, "GENERATE", "V<15,10,-25>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 4, "GENERATE", "V<285,10,-185>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 5, "GENERATE", "V<315,10,-185>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 6, "GENERATE", "V<235,10,-155>/V<0,90,0>")
be:sd("MODELCTRL", "g_dlasergun", 7, "GENERATE", "V<365,10,-125>/V<0,-90,0>")
-- The healing place, with its glow. matc01.lua does the healing.
be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-160,10,410>/V<0,0,0>")
be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-160,10,410>/V<0,0,0>")
-- Fire floors 0 to 3; the areas matt02, matt04, matt05 and matt09 switch them on while a player is there.
be:sd("MODELCTRL", "g_dfirefloor", 0, "GENERATE", "V<0,10,220>/V<0,0,0>")
be:sd("MODELCTRL", "g_dfirefloor", 1, "GENERATE", "V<0,10,-100>/V<0,0,0>")
be:sd("MODELCTRL", "g_dfirefloor", 2, "GENERATE", "V<240,10,-20>/V<0,0,0>")
be:sd("MODELCTRL", "g_dfirefloor", 3, "GENERATE", "V<-240,10,-20>/V<0,0,0>")
-- The pair of buttons for door 11. They go off again by themselves, so both have to be on together.
be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<-160,10,255>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<-85,10,255>/V<0,0,0>")
-- The seven buttons that stay on once hit (hit_g_dbutton1.lua).
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<240,10,-180>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<360,10,-100>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<240,10,-60>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<40,10,220>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 4, "GENERATE", "V<-240,10,20>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 5, "GENERATE", "V<-210,10,-340>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 6, "GENERATE", "V<-40,10,-100>/V<0,0,0>")
-- Flag 131: the breakable wall has been destroyed. Until then the g_dcap objects, flat lids over the floor plan, hide
-- the room behind it.
if be:FLGisOn(131) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<40,0,380>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<80,0,380>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<120,0,340>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<120,0,380>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<120,0,420>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<160,0,340>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<160,0,380>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<160,0,420>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<200,0,340>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 9, "GENERATE", "V<200,0,380>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 10, "GENERATE", "V<200,0,420>/V<0,0,0>")
end
-- The dungeon's recorder, which shows the map of this area to whoever talks to it.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<0,10,25>/V<0,0,0>")
-- Flags 110 to 119: box groups 1 to 10 are finished. Only the others are put out.
for flagNo = 1, 10 do
    if be:FLGisOn(flagNo + 109) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", flagNo))
    end
end
-- The breakable wall itself, unless it was destroyed earlier (flag 131).
if be:FLGisOn(131) ~= 1 then
    be:sd("MODELCTRL", "g_dtbkwall", 0, "GENERATE", "V<15,10,380>/V<0,-90,0>")
end
-- The sign on each shut door: SQ_BUTTON means a button opens it, SQ_CLEAR means an enemy group has to be beaten.
be:sd("MODELCTRL", "g_dtdoor", 0, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 1, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 2, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 3, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 6, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 7, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 8, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 9, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 10, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 11, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 12, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 13, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 14, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 15, "SQ_CLEAR")
be:sd("MODELCTRL", "g_dtdoor", 16, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 17, "SQ_BUTTON")
be:sd("MODELCTRL", "g_dtdoor", 18, "SQ_CLEAR")
-- Flags 120 to 123 and 126 to 128: buttons 0 to 6 have been hit. SQ_POWERON makes a button ready, SQ_SILENTON shows
-- it as already on.
if be:FLGisOn(120) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
end
if be:FLGisOn(121) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
end
-- Door 9 needs both button 0 (flag 120) and button 1 (flag 121).
if be:FLGisOn(120) + be:FLGisOn(121) == 2 then
    be:sd("MODELCTRL", "g_dtdoor", 9, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
end
-- Button 2 (flag 122): doors 6 and 7, on both sides of fire floor 2. OFFHIT lets players pass the invisible wall.
if be:FLGisOn(122) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dtdoor", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 7, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Button 3 (flag 123): doors 0 and 1, on both sides of fire floor 0.
if be:FLGisOn(123) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dtdoor", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
end
-- Button 4 (flag 126): doors 13 and 14, on both sides of fire floor 3.
if be:FLGisOn(126) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dtdoor", 13, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 14, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT")
end
-- Button 5 (flag 127): door 17.
if be:FLGisOn(127) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 5, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 5, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dtdoor", 17, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall18", 0, "OFFHIT")
end
-- Button 6 (flag 128): doors 2 and 3, on both sides of fire floor 1.
if be:FLGisOn(128) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 6, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 6, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dtdoor", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flags 124 and 125: the paired buttons are on. With both, door 11 stays open; with only one, the pair starts afresh.
if be:FLGisOn(124) + be:FLGisOn(125) == 2 then
    be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_dtdoor", 11, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
else
    be:FLGset(124, 0)
    be:FLGset(125, 0)
    be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_POWERON")
end
-- Flag 129: wall button 0 was hit, door 8 is open. Flag 130 below: wall button 1, door 16.
if be:FLGisOn(129) == 1 then
    be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dtdoor", 8, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
end
if be:FLGisOn(130) == 1 then
    be:sd("MODELCTRL", "g_dwbutton1", 1, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dtdoor", 16, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall17", 0, "OFFHIT")
end
-- From here the doors opened by beating enemies. Flag 102: enemy group 3 is finished, doors 4 and 5 are open.
if be:FLGisOn(102) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Flag 104: enemy group 5 is finished, door 10 is open.
if be:FLGisOn(104) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 10, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
end
-- Flag 105: enemy group 6 is finished, door 12 is open.
if be:FLGisOn(105) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 12, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
end
-- Flag 107: enemy group 8 is finished, door 15 is open.
if be:FLGisOn(107) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 15, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT")
end
-- Flag 109: enemy group 10 is finished, door 18 is open.
if be:FLGisOn(109) == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 18, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall19", 0, "OFFHIT")
end
-- Covers the picture in black at once; first.lua fades it in.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 291: the recorder has shown the map of this floor. The map is then on the screen from the start, with a marker
-- for each player.
if be:FLGisOn(291) == 1 then
    if be:MDLisLive("j_map206f1", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map206f1", 0, "GENERATE", "SQ_OPEN")
    end
    local local_2
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
