-- start.lua
-- Sets the stage up once its files are loaded, before the party enters: players, doors, traps, coffins, boxes,
-- breakable stones and towers, and buttons whose kind depends on the number of players. Flags 133 to 174 keep what
-- was done on an earlier visit: opened doors stay open, finished boxes and destroyed stones and towers stay away.
local local_0
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.1,1.1,0.9>/V<1.1,1.1,0.9>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.23,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- Entrance 2: the players are hidden at first, because first.lua brings them in by the 'trans' entrance; otherwise
-- they walk in.
if be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The Gate Disk pad. It has no power until enemy group 3 is finished (flag 135).
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<-200,40,120>/V<0,0,0>")
-- The button that opens doors 0 and 1 when it is hit (flag 165).
be:sd("MODELCTRL", "g_dwbutton1", 0, "GENERATE", "V<-200,40,45>/V<0,180,0>")
be:sd("MODELCTRL", "g_d2torch", 0, "GENERATE", "V<-350,40,295>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 1, "GENERATE", "V<-290,40,295>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 2, "GENERATE", "V<170,40,-145>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 3, "GENERATE", "V<230,40,-145>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 4, "GENERATE", "V<275,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 5, "GENERATE", "V<365,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 6, "GENERATE", "V<275,40,145>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 7, "GENERATE", "V<365,40,145>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 8, "GENERATE", "V<50,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2torch", 9, "GENERATE", "V<110,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 0, "GENERATE", "V<-245,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 1, "GENERATE", "V<-155,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 2, "GENERATE", "V<45,40,-145>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 3, "GENERATE", "V<45,40,-55>/V<0,0,0>")
-- The two pharaoh coffins belong to enemy groups 1 and 12; they stand open once their group is finished.
be:sd("MODELCTRL", "g_dpharocoffin", 0, "GENERATE", "V<-320,40,295>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpharocoffin", 1, "GENERATE", "V<80,40,55>/V<0,0,0>")
-- Ten damage floors, switched on by matt02.lua while a player is in their area.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<160,65,320>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<180,65,320>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<200,65,300>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<220,65,280>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<220,65,260>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 5, "GENERATE", "V<260,65,260>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 6, "GENERATE", "V<260,65,280>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 7, "GENERATE", "V<280,65,300>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 8, "GENERATE", "V<300,65,320>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 9, "GENERATE", "V<320,65,320>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 0, "GENERATE", "V<-360,40,-345>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 1, "GENERATE", "V<-280,40,-345>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 2, "GENERATE", "V<200,40,-145>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 3, "GENERATE", "V<440,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 4, "GENERATE", "V<470,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 5, "GENERATE", "V<490,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 6, "GENERATE", "V<520,40,55>/V<0,0,0>")
-- Arrow shooters: matt03.lua works 0 and 1, matt04.lua works 2 and 3, while a player is in the area.
be:sd("MODELCTRL", "g_darrowshotter", 0, "GENERATE", "V<-605,40,135>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 1, "GENERATE", "V<-605,40,65>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 2, "GENERATE", "V<455,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 3, "GENERATE", "V<505,40,55>/V<0,0,0>")
-- The healing place; matc02.lua makes it work.
be:sd("MODELCTRL", "g_dallhealeffect", 0, "GENERATE", "V<-320,40,-330>/V<0,0,0>")
be:sd("MODELCTRL", "g_dallhealbase", 0, "GENERATE", "V<-320,40,-330>/V<0,0,0>")
-- Twelve doors, 0 to 11. The invisible wall in each is doorwall with the door's number plus one.
be:sd("MODELCTRL", "g_d2door", 0, "GENERATE", "V<-140,40,100>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d2door", 1, "GENERATE", "V<-260,40,100>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 2, "GENERATE", "V<-500,40,100>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 3, "GENERATE", "V<-320,65,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 4, "GENERATE", "V<-320,65,-200>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 5, "GENERATE", "V<-220,40,-300>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d2door", 6, "GENERATE", "V<-180,40,-300>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d2door", 7, "GENERATE", "V<-40,40,-400>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 8, "GENERATE", "V<-40,40,-200>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 9, "GENERATE", "V<-40,40,40>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 10, "GENERATE", "V<380,40,100>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d2door", 11, "GENERATE", "V<240,65,360>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2base", 0, "GENERATE", "V<-240,40,60>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2base", 1, "GENERATE", "V<-160,40,60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d2base", 2, "GENERATE", "V<40,40,-140>/V<0,270,0>")
be:sd("MODELCTRL", "g_d2base", 3, "GENERATE", "V<40,40,-60>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbasewall", 0, "GENERATE", "V<-240,40,60>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbasewall", 1, "GENERATE", "V<-160,40,60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbasewall", 2, "GENERATE", "V<40,40,-140>/V<0,270,0>")
be:sd("MODELCTRL", "g_dbasewall", 3, "GENERATE", "V<40,40,-60>/V<0,180,0>")
-- Two recorders; talking to one shows the map of this block and sets flag 292.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<-40,40,-495>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<-740,40,300>/V<0,0,0>")
-- Box group 2 calls enemy group 4. If that group is not beaten yet (flag 136), flag 152 is cleared, so that this box
-- stands here again to call it.
if be:FLGisOn(136) ~= 1 then
    be:FLGset(152, 0)
end
-- The same for box group 9, which calls enemy group 9 (flag 141 when beaten).
if be:FLGisOn(141) ~= 1 then
    be:FLGset(159, 0)
end
-- Box groups 1 to 9, each only while its flag (151 to 159: group finished) is off.
for i = 1, 9 do
    if be:FLGisOn(i + 150) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", i))
    end
end
-- Seven breakable stones, each only while its flag (166 to 172: stone destroyed) is off.
if be:FLGisOn(166) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 0, "GENERATE", "V<-380,40,340>/V<0,0,0>")
end
if be:FLGisOn(167) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 1, "GENERATE", "V<-260,40,340>/V<0,0,0>")
end
if be:FLGisOn(168) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 2, "GENERATE", "V<-100,40,100>/V<0,0,0>")
end
if be:FLGisOn(169) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 3, "GENERATE", "V<-560,40,120>/V<0,0,0>")
end
if be:FLGisOn(170) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 4, "GENERATE", "V<-560,40,80>/V<0,0,0>")
end
if be:FLGisOn(171) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 5, "GENERATE", "V<150,40,100>/V<0,0,0>")
end
if be:FLGisOn(172) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 6, "GENERATE", "V<170,40,100>/V<0,0,0>")
end
-- Two towers, left out once destroyed (flags 173, 174). While tower 0 stands, groups 2, 13, 14, 15 start again; with
-- tower 1, groups 10, 16, 17, 18.
if be:FLGisOn(173) ~= 1 then
    be:sd("MODELCTRL", "g_d2dktower", 0, "GENERATE", "V<-740,40,340>/V<0,0,0>")
end
if be:FLGisOn(174) ~= 1 then
    be:sd("MODELCTRL", "g_d2dktower", 1, "GENERATE", "V<660,40,340>/V<0,0,0>")
end
-- The sign on each closed door: SQ_BUTTON find the button, SQ_CLEAR beat the enemies, SQ_BOSS the boss is behind it.
be:sd("MODELCTRL", "g_d2door", 0, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 1, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 5, "SQ_BOSS")
be:sd("MODELCTRL", "g_d2door", 6, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 7, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 8, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 9, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 10, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 11, "SQ_CLEAR")
-- How many of the four buttons for door 6 are on (flags 160 to 163).
local local_1 = be:FLGisOn(160) + be:FLGisOn(161) + be:FLGisOn(162) + be:FLGisOn(163)
-- With two or more players there are as many g_dbutton2 as players; alone there is none. These go off again, so all
-- must be on together.
if be:SYSgetPlayerNinzu() == 4 then
    be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<-200,40,-340>/V<0,0,0>")
    -- Not all four were on at once: this button starts off again.
    if local_1 ~= 4 then
        be:FLGset(160, 0)
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
    end
else
    -- With fewer players a g_dbutton1 stands here instead; it stays on once hit.
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-200,40,-340>/V<0,0,0>")
    if be:FLGisOn(160) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    end
end
-- Button 3 is of the kind that goes off again with three or more players.
if be:SYSgetPlayerNinzu() >= 3 then
    be:sd("MODELCTRL", "g_dbutton2", 3, "GENERATE", "V<-200,40,-260>/V<0,0,0>")
    if local_1 ~= 4 then
        be:FLGset(163, 0)
        be:sd("MODELCTRL", "g_dbutton2", 3, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton2", 3, "SQ_ONLOOP")
    end
else
    be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<-200,40,-260>/V<0,0,0>")
    if be:FLGisOn(163) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON")
    end
end
-- Buttons 1 and 2 are of the kind that goes off again with two or more players; alone, all four stay on.
if be:SYSgetPlayerNinzu() >= 2 then
    be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<-200,40,-325>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 2, "GENERATE", "V<-200,40,-275>/V<0,0,0>")
    if local_1 ~= 4 then
        be:FLGset(161, 0)
        be:FLGset(162, 0)
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_POWERON")
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_ONLOOP")
    end
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-200,40,-325>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-200,40,-275>/V<0,0,0>")
    if be:FLGisOn(161) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    end
    if be:FLGisOn(162) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
    end
end
-- All four buttons were on: door 6 is already open and its invisible wall is gone.
if local_1 == 4 then
    be:sd("MODELCTRL", "g_d2door", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
end
-- Button 4 works alone and opens door 9 (flag 164).
be:sd("MODELCTRL", "g_dbutton1", 4, "GENERATE", "V<-40,40,20>/V<0,0,0>")
if be:FLGisOn(164) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d2door", 9, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
end
-- The button g_dwbutton1 was hit earlier: doors 0 and 1 are open.
if be:FLGisOn(165) == 1 then
    be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d2door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d2door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
end
-- Door 5 is open at every start. The last of the four buttons closes it; matt01.lua opens it again when g_door06 says
-- it is shut.
be:sd("MODELCTRL", "g_d2door", 5, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
g_door06 = 1
-- Enemy group 1 is finished: coffin 0 stands open.
if be:FLGisOn(133) == 1 then
    be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_OPEN")
    g_pharaoh01 = 1
end
-- Enemy group 3 is finished: the Gate Disk pad has power.
if be:FLGisOn(135) == 1 then
    be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
    g_security = 1
end
-- From here on, doors whose enemy group was beaten earlier are open: door 2 for group 4.
if be:FLGisOn(136) == 1 then
    be:sd("MODELCTRL", "g_d2door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Enemy group 5 is finished: doors 3 and 4.
if be:FLGisOn(137) == 1 then
    be:sd("MODELCTRL", "g_d2door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d2door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Enemy group 6 is finished: doors 7 and 8.
if be:FLGisOn(138) == 1 then
    be:sd("MODELCTRL", "g_d2door", 7, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d2door", 8, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
end
-- Enemy group 9 is finished: door 10.
if be:FLGisOn(141) == 1 then
    be:sd("MODELCTRL", "g_d2door", 10, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
end
-- Enemy group 11 is finished: door 11.
if be:FLGisOn(143) == 1 then
    be:sd("MODELCTRL", "g_d2door", 11, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
end
-- Enemy group 12 is finished: coffin 1 stands open.
if be:FLGisOn(144) == 1 then
    be:sd("MODELCTRL", "g_dpharocoffin", 1, "SQ_OPEN")
    g_pharaoh12 = 1
end
-- Covers the picture in black until the stage begins.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- A recorder has shown the map before: it is there from the start, with a cursor for each player.
if be:FLGisOn(292) == 1 then
    if be:MDLisLive("j_map205b2", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map205b2", 0, "GENERATE", "SQ_OPEN")
    end
    local local_2
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
