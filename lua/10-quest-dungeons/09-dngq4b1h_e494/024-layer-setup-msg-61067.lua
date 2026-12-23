-- start.lua
-- Sets the stage of the quest Captive Dungeon up once its files are loaded: places players, doors, traps, buttons,
-- coffin, boxes and Guilmon, and restores what the flags say is already done. If counter 2 is not yet 904, the number
-- of this dungeon, the quest is new and the stage flags 100 to 299 are cleared first.

-- The stage's texts: quest start, the warning that HP cannot be recovered, quest failed, and two pages spoken by a
-- person.
mswk61067 = "TALKFONT01/font00/I<1>"
mswk61068 = "TALKFONT01/font00/I<2>"
mswk61071 = "TALKFONT01/font00/I<3>"
mswk61072 = "TALKFONT02/font00/I<4>"
mswk61073 = "TALKFONT02/font00/I<5>"
local local_0
funcStartLayerSet()
-- Only if the light setting of the options is not 0: colours of the stage's two lights.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.1,1.1,0.9>/V<1.1,1.1,0.9>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.23,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- Counter 2 holds the dungeon that flags 100 to 299 belong to; 904 is this one. Another number means that the party
-- has just begun it.
local local_1 = 904
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
    -- Set only when the quest is new. first.lua plays its opening scene with a message on the first entry.
    g_intro = 1
end
-- The 16 doors, all placed shut. The last word is the sign on the door: SQ_CLEAR beat the enemies, SQ_BOSS a boss is
-- behind it, SQ_BUTTON find the button.
be:sd("MODELCTRL", "g_d2door", 0, "GENERATE", "V<-520,40,-260>/V<0,-90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 1, "GENERATE", "V<-320,40,-260>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 2, "GENERATE", "V<-380,40,-320>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 3, "GENERATE", "V<-260,40,-320>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 4, "GENERATE", "V<-320,40,-380>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 5, "GENERATE", "V<240,40,-220>/V<0,-90,0>/SQ_BOSS")
be:sd("MODELCTRL", "g_d2door", 6, "GENERATE", "V<300,40,-320>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 7, "GENERATE", "V<360,40,-380>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 8, "GENERATE", "V<520,40,-140>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 9, "GENERATE", "V<520,40,-20>/V<0,90,0>/SQ_BOSS")
be:sd("MODELCTRL", "g_d2door", 10, "GENERATE", "V<460,40,-80>/V<0,0,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 11, "GENERATE", "V<460,40,40>/V<0,0,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 12, "GENERATE", "V<460,40,200>/V<0,0,0>/SQ_BOSS")
be:sd("MODELCTRL", "g_d2door", 13, "GENERATE", "V<460,40,320>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 14, "GENERATE", "V<-960,40,-140>/V<0,-90,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 15, "GENERATE", "V<-780,40,-80>/V<0,0,0>/SQ_BUTTON")
-- The 14 arrow traps. The areas of matt03.lua (trap 4) and matt06.lua (all others) turn them on and off.
be:sd("MODELCTRL", "g_darrowshotter", 0, "GENERATE", "V<-1025,40,100>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 1, "GENERATE", "V<-980,40,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 2, "GENERATE", "V<-1025,40,20>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 3, "GENERATE", "V<-980,40,-25>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 4, "GENERATE", "V<580,40,-185>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 5, "GENERATE", "V<-940,40,-55>/V<0,180,0>")
be:sd("MODELCTRL", "g_darrowshotter", 6, "GENERATE", "V<-895,40,-100>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 7, "GENERATE", "V<-1025,40,-140>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 8, "GENERATE", "V<-775,40,60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 9, "GENERATE", "V<-820,40,15>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 10, "GENERATE", "V<-695,40,-60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 11, "GENERATE", "V<-820,40,-225>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 12, "GENERATE", "V<-695,40,-225>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 13, "GENERATE", "V<-735,40,-265>/V<0,0,0>")
-- Button 0 opens nothing when hit; button 1 opens door 14, button 2 door 15.
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<160,40,-220>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-940,40,-140>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-820,40,-60>/V<0,0,0>")
-- Damage floors 1 to 4 are switched by the area of matt01.lua, 5 to 8 by that of matt05.lua.
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<-180,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<-150,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<-120,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<-90,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 5, "GENERATE", "V<460,40,75>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 6, "GENERATE", "V<460,40,110>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 7, "GENERATE", "V<460,40,145>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 8, "GENERATE", "V<460,40,180>/V<0,-90,0>")
-- The pharaoh's coffin, which matg05.lua sets off when it starts enemy group 5.
be:sd("MODELCTRL", "g_dpharocoffin", 0, "GENERATE", "V<-60,40,-425>/V<0,0,0>")
-- The two switches that must be on together. They stand between door 10 and door 11 and open one of them.
be:sd("MODELCTRL", "g_dwbutton2", 0, "GENERATE", "V<405,40,-35>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dwbutton2", 1, "GENERATE", "V<405,40,-5>/V<0,-90,0>")
-- Guilmon, whom the players can talk to.
be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<-20,40,-220>/V<0,90,0>")
-- Box groups 1 and 2, unless flag 108 or 109 says that they are finished.
for flagNo = 1, 2 do
    if be:FLGisOn(flagNo + 107) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-H%02d", flagNo))
    end
end
-- Flag 115: the breakable stone has been destroyed, so it is not placed again.
if be:FLGisOn(115) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 0, "GENERATE", "V<30,40,-220>/V<0,180,0>")
end
-- Flags 100 to 103: enemy groups 1 to 4 are beaten. The doors each group opened stand open, and the invisible walls
-- in them are off.
if be:FLGisOn(100) == 1 then
    be:sd("MODELCTRL", "g_d2door", 0, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
if be:FLGisOn(101) == 1 then
    be:sd("MODELCTRL", "g_d2door", 1, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d2door", 2, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
if be:FLGisOn(102) == 1 then
    be:sd("MODELCTRL", "g_d2door", 3, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
if be:FLGisOn(103) == 1 then
    be:sd("MODELCTRL", "g_d2door", 4, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Flag 104: group 5 is beaten, so the coffin is shown open.
if be:FLGisOn(104) == 1 then
    be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_OPEN")
end
-- Flag 105: group 6 is beaten, door 7 is open.
if be:FLGisOn(105) == 1 then
    be:sd("MODELCTRL", "g_d2door", 7, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Flag 107: group 8 is beaten, door 13 is open. Door 12 then stays shut; nothing here says why.
if be:FLGisOn(107) == 1 then
    be:sd("MODELCTRL", "g_d2door", 13, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
else
    -- Group 8 not beaten yet: door 12 stands open to let the party in. matg08.lua shuts it when all are inside and
    -- the fight starts.
    be:sd("MODELCTRL", "g_d2door", 12, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
end
-- Flag 110: the area of matt02.lua has opened door 5.
if be:FLGisOn(110) == 1 then
    be:sd("MODELCTRL", "g_d2door", 5, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Flags 111 and 112: doors 8 and 9 were opened by beating group 7. matt04.lua shuts them and clears the flags.
if be:FLGisOn(111) == 1 then
    be:sd("MODELCTRL", "g_d2door", 8, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
end
if be:FLGisOn(112) == 1 then
    be:sd("MODELCTRL", "g_d2door", 9, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
end
-- Flags 117 and 118: switch 0 and switch 1 are on.
if be:FLGisOn(117) == 1 then
    be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_ONLOOP")
end
if be:FLGisOn(118) == 1 then
    be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
end
-- Both on: door 10 is open if a switch had gone off before (flag 119), otherwise door 11.
if be:FLGisOn(117) == 1 and be:FLGisOn(118) == 1 then
    if be:FLGisOn(119) == 1 then
        be:sd("MODELCTRL", "g_d2door", 10, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_d2door", 11, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
    end
end
-- Door 6 is always open at first; matg06.lua shuts it for the fight with group 6.
be:sd("MODELCTRL", "g_d2door", 6, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
-- Flags 141 and 142: buttons 1 and 2 have been hit, so they stay on and doors 14 and 15 are open. Otherwise the
-- buttons are made ready.
if be:FLGisOn(141) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d2door", 14, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
end
if be:FLGisOn(142) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d2door", 15, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
end
-- The picture begins dark.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
