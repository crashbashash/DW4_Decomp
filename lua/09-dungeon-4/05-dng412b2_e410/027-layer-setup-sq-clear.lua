-- start.lua
-- Sets up the stage once its files are loaded: places players, doors, barriers, damage floors, laser guns, healing
-- place and security gate, and starts the box groups. The stage's flags decide what is already open, powered, broken
-- or finished, and whether the map shows.
local local_0
funcStartLayerSet()
-- Only with the light setting of the options not at 0: the stage gets its own light colours.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.9,1.0,0.9>/V<1.0,0.9,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.18,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- At entrance 2 the players stay hidden for now: first.lua brings them in by the 'trans' entrance there, and walking
-- in at the others.
if be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The seven doors, numbered from 0. Door 0 belongs to the fight with enemy group 5, doors 1 and 2 to group 9, door 4
-- to group 14, doors 5 and 6 to group 13.
be:sd("MODELCTRL", "g_d4door", 0, "GENERATE", "V<-40,40,40>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 1, "GENERATE", "V<-100,65,300>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 2, "GENERATE", "V<-100,65,500>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 3, "GENERATE", "V<160,40,560>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 4, "GENERATE", "V<280,40,560>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 5, "GENERATE", "V<340,40,420>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 6, "GENERATE", "V<340,40,540>/V<0,0,0>")
-- Two kinds of barriers, twelve and four, in one square block; all are switched on further down.
be:sd("MODELCTRL", "g_dbarrierp", 0, "GENERATE", "V<205,40,355>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierp", 1, "GENERATE", "V<235,40,355>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierp", 2, "GENERATE", "V<175,40,385>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierp", 3, "GENERATE", "V<205,40,385>/V<0,135,0>")
be:sd("MODELCTRL", "g_dbarrierp", 4, "GENERATE", "V<235,40,385>/V<0,45,0>")
be:sd("MODELCTRL", "g_dbarrierp", 5, "GENERATE", "V<265,40,385>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbarrierp", 6, "GENERATE", "V<175,40,415>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierp", 7, "GENERATE", "V<205,40,415>/V<0,-135,0>")
be:sd("MODELCTRL", "g_dbarrierp", 8, "GENERATE", "V<235,40,415>/V<0,-45,0>")
be:sd("MODELCTRL", "g_dbarrierp", 9, "GENERATE", "V<265,40,415>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbarrierp", 10, "GENERATE", "V<205,40,445>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbarrierp", 11, "GENERATE", "V<235,40,445>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbarrierw6", 0, "GENERATE", "V<205,40,385>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw6", 1, "GENERATE", "V<235,40,385>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbarrierw6", 2, "GENERATE", "V<205,40,415>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbarrierw6", 3, "GENERATE", "V<235,40,415>/V<0,180,0>")
-- Damage floors 0 to 23. The area scripts matt01 to matt04 switch them on while a player is near.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<50,40,-400>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<70,40,-400>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<20,40,-370>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<20,40,-350>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<100,40,-370>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 5, "GENERATE", "V<100,40,-350>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 6, "GENERATE", "V<50,40,-320>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 7, "GENERATE", "V<70,40,-320>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 8, "GENERATE", "V<-120,40,-200>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 9, "GENERATE", "V<-120,40,-180>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 10, "GENERATE", "V<-120,40,-160>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 11, "GENERATE", "V<-80,40,-200>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 12, "GENERATE", "V<-80,40,-180>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 13, "GENERATE", "V<-80,40,-160>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 14, "GENERATE", "V<-60,40,-10>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 15, "GENERATE", "V<220,40,360>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 16, "GENERATE", "V<220,40,380>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 17, "GENERATE", "V<180,40,400>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 18, "GENERATE", "V<200,40,400>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 19, "GENERATE", "V<220,40,400>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 20, "GENERATE", "V<240,40,400>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 21, "GENERATE", "V<260,40,400>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 22, "GENERATE", "V<220,40,420>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 23, "GENERATE", "V<220,40,440>/V<0,-90,0>")
-- The healing place and its light effect.
be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-440,40,560>/V<0,90,0>")
be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-440,40,560>/V<0,0,0>")
-- Four laser guns, each switched on by its own area script, matt05 to matt08, while a player is in the area.
be:sd("MODELCTRL", "g_dlasergun", 0, "GENERATE", "V<-30,40,-230>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dlasergun", 1, "GENERATE", "V<225,40,-5>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 2, "GENERATE", "V<175,40,45>/V<0,90,0>")
be:sd("MODELCTRL", "g_dlasergun", 3, "GENERATE", "V<-145,40,-40>/V<0,90,0>")
-- The security gate, the pad for the Gate Disk. It has no power until enemy group 2 is finished.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<260,40,-400>/V<0,0,0>")
-- Flag 283: the breakable wall has been broken. While it is off, nine flat lids (the g_dcap objects) hide the room
-- behind the wall.
if be:FLGisOn(283) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<60,30,-240>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<100,30,-240>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<20,30,-200>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<60,30,-200>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<100,30,-200>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<140,30,-200>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<180,30,-200>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<60,30,-160>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<100,30,-160>/V<0,0,0>")
else
    -- The wall is already broken, so no lids are placed. Who reads this global is not shown here.
    g_dcap = 1
end
-- Two recorders. Hitting one shows the map of this block and sets flag 292.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<-100,65,525>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<80,40,-200>/V<0,0,0>")
-- Flags 271 to 282: box groups 1 to 12 are finished. Only groups whose flag is off are placed.
for ramNo = 1, 12 do
    if be:FLGisOn(ramNo + 270) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", ramNo))
    end
end
-- The breakable wall itself, only while it is unbroken (flag 283).
if be:FLGisOn(283) ~= 1 then
    be:sd("MODELCTRL", "g_d4bkwall", 0, "GENERATE", "V<205,40,-200>/V<0,90,0>")
    -- Chooses the form of the wall in which its right end is left out.
    be:sd("MODELCTRL", "g_d4bkwall", 0, "SQ_CUTRIGHT")
end
-- Flags 284 and 285: scrap object 0 or 1 has been destroyed (set by ded_g_dscrap.lua). A destroyed one stays gone.
if be:FLGisOn(284) ~= 1 then
    be:sd("MODELCTRL", "g_dscrap", 0, "GENERATE", "V<-80,40,-40>/V<0,90,0>")
end
if be:FLGisOn(285) ~= 1 then
    be:sd("MODELCTRL", "g_dscrap", 1, "GENERATE", "V<-395,40,560>/V<0,90,0>")
end
-- All doors first get the sign that the enemies must be beaten; the open ones are switched further down.
be:sd("MODELCTRL", "g_d4door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 5, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 6, "SQ_CLEAR")
-- Flag 257: enemy group 2 is finished, so the security gate has power at once. The global lets matc01.lua handle the
-- Gate Disk.
if be:FLGisOn(257) == 1 then
    be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
    g_security = 1
end
-- Flag 260: enemy group 5 is finished, so door 0 is already open and its invisible wall can be passed.
if be:FLGisOn(260) == 1 then
    be:sd("MODELCTRL", "g_d4door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flag 264: enemy group 9 is finished, so door 2 is already open. Otherwise it stays shut until that group is beaten.
if be:FLGisOn(264) == 1 then
    be:sd("MODELCTRL", "g_d4door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Switches all barriers on.
for ramNo = 0, 3 do
    be:sd("MODELCTRL", "g_dbarrierw6", ramNo, "SQ_POWERON")
end
for ramNo = 0, 11 do
    be:sd("MODELCTRL", "g_dbarrierp", ramNo, "SQ_POWERON")
end
-- Doors 1 and 3 to 6 always start open. The area scripts of groups 9, 13 and 14 shut doors 1, 4, 5 and 6 for their
-- fights; no note of this stage names a use for door 3.
be:sd("MODELCTRL", "g_d4door", 1, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 3, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 4, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 6, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
-- The screen is dark at first; then the players' status panels are made.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 292: a recorder has already shown the map of this block. The map and a cursor for each player then appear by
-- themselves.
if be:FLGisOn(292) == 1 then
    if be:MDLisLive("j_map412b2", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map412b2", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
