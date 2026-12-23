-- start.lua
-- Sets up the stage once its files are loaded: places the players, doors, traps, buttons, breakable walls and Girumon
-- (Guilmon). Then restores from flags 100 to 145 what is already open, beaten or broken, so that a return finds it as
-- it was left. When the party comes from another dungeon (counter 2 is not 904), it first clears flags 100 to 299.
mswk61067 = "TALKFONT01/font00/I<1>"
mswk61068 = "TALKFONT01/font00/I<2>"
mswk61071 = "TALKFONT01/font00/I<3>"
mswk61072 = "TALKFONT02/font00/I<4>"
mswk61073 = "TALKFONT02/font00/I<5>"
local local_0
funcStartLayerSet()
-- Sets the colours of the stage's two lights, only when the light setting of the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.1,1.1,0.9>/V<1.1,1.1,0.9>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.23,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- 904 is this dungeon's number in counter 2, which remembers whose flags 100 to 299 are stored.
local local_1 = 904
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
    -- Marks a new visit to the dungeon. On the first entry first.lua plays a camera scene with a message.
    g_intro = 1
end
-- The 14 doors, all shut at first. The last value is the sign on the door: SQ_CLEAR beat the enemies, SQ_BUTTON find
-- the button, SQ_BOSS the boss is behind it.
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
-- The 16 arrow shooters. Areas on the ground (matt03, 06, 10, 12) switch them on while a player is inside.
be:sd("MODELCTRL", "g_darrowshotter", 0, "GENERATE", "V<-575,40,-60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 1, "GENERATE", "V<-495,40,-60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 2, "GENERATE", "V<-665,40,-100>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 3, "GENERATE", "V<-660,40,-225>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 4, "GENERATE", "V<580,40,-185>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 5, "GENERATE", "V<-740,40,-135>/V<0,180,0>")
be:sd("MODELCTRL", "g_darrowshotter", 6, "GENERATE", "V<-825,40,-100>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 7, "GENERATE", "V<-905,40,-60>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 8, "GENERATE", "V<-860,40,-105>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 9, "GENERATE", "V<-815,40,-140>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 10, "GENERATE", "V<-1065,40,-60>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 11, "GENERATE", "V<-935,40,-220>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 12, "GENERATE", "V<-980,40,-265>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 13, "GENERATE", "V<-860,40,-215>/V<0,180,0>")
be:sd("MODELCTRL", "g_darrowshotter", 14, "GENERATE", "V<-780,40,-215>/V<0,180,0>")
be:sd("MODELCTRL", "g_darrowshotter", 15, "GENERATE", "V<-700,40,-215>/V<0,180,0>")
-- The floor button; matt09.lua makes it ready again when nobody is left in its area.
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<160,40,-220>/V<0,0,0>")
-- The 17 damage floors, also switched on only while a player is in their area (matt01, 05, 07, 11, 12).
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-720,40,-180>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<-180,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<-150,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<-120,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<-90,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 5, "GENERATE", "V<460,40,75>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 6, "GENERATE", "V<460,40,110>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 7, "GENERATE", "V<460,40,145>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 8, "GENERATE", "V<460,40,180>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 9, "GENERATE", "V<-700,40,-180>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 10, "GENERATE", "V<-680,40,-180>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 11, "GENERATE", "V<-950,40,-140>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 12, "GENERATE", "V<-930,40,-140>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 13, "GENERATE", "V<-840,40,-260>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 14, "GENERATE", "V<-800,40,-260>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 15, "GENERATE", "V<-760,40,-260>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 16, "GENERATE", "V<-720,40,-260>/V<0,0,0>")
-- The pharaoh's coffin: matg05.lua sets it off together with enemy group 5.
be:sd("MODELCTRL", "g_dpharocoffin", 0, "GENERATE", "V<-60,40,-425>/V<0,0,0>")
-- The two wall buttons; both must be on to open door 11 or door 10.
be:sd("MODELCTRL", "g_dwbutton2", 0, "GENERATE", "V<405,40,-35>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dwbutton2", 1, "GENERATE", "V<405,40,-5>/V<0,-90,0>")
-- The g_dcap objects are flat lids that hide a room behind breakable walls. This one goes when wall 0 or 1 is broken
-- (flags 141, 142).
if be:FLGisOn(141) ~= 1 and be:FLGisOn(142) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-700,30,-140>/V<0,0,0>")
end
-- The same for the room behind walls 2 to 4 (flags 143 to 145).
if be:FLGisOn(143) ~= 1 and be:FLGisOn(144) ~= 1 and be:FLGisOn(145) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<-980,30,-140>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-940,30,-140>/V<0,0,0>")
end
be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<-20,40,-220>/V<0,90,0>")
-- Box groups 1 and 2 are placed only while flags 108 and 109 (group finished) are off, so that opened boxes do not
-- come back.
for flagNo = 1, 2 do
    if be:FLGisOn(flagNo + 107) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-V%02d", flagNo))
    end
end
-- Flag 115: the breakable stone was destroyed.
if be:FLGisOn(115) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 0, "GENERATE", "V<30,40,-220>/V<0,180,0>")
end
-- Flags 141 to 145: breakable walls 0 to 4, one flag each, set when that wall is destroyed. SQ_CUT... says which ends
-- of a wall are left out.
if be:FLGisOn(141) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkwall", 0, "GENERATE", "V<-700,40,-115>/V<0,0,0>/SQ_CUTRIGHT")
end
if be:FLGisOn(142) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkwall", 1, "GENERATE", "V<-700,40,-165>/V<0,180,0>")
end
if be:FLGisOn(143) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkwall", 2, "GENERATE", "V<-915,40,-140>/V<0,90,0>/SQ_CUTRIGHT")
end
if be:FLGisOn(144) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkwall", 3, "GENERATE", "V<-940,40,-115>/V<0,0,0>/SQ_CUTBOTH")
end
if be:FLGisOn(145) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkwall", 4, "GENERATE", "V<-1005,40,-140>/V<0,-90,0>")
end
-- From here: doors that are open already. Flags 100 to 103 mean that enemy groups 1 to 4 are finished. OFFHIT lets
-- the players through the doorway.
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
-- Flag 104: enemy group 5, the one started with the coffin, is finished, so the coffin stands open.
if be:FLGisOn(104) == 1 then
    be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_OPEN")
end
-- Flag 105: enemy group 6 is finished.
if be:FLGisOn(105) == 1 then
    be:sd("MODELCTRL", "g_d2door", 7, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Flag 107: enemy group 8 is finished, so the door onward is open. Before that, door 12 stands open to let the party
-- in; matg08.lua shuts it for the fight.
if be:FLGisOn(107) == 1 then
    be:sd("MODELCTRL", "g_d2door", 13, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_d2door", 12, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
end
-- Flag 110: a player has already entered the area that opens door 5 (matt02.lua).
if be:FLGisOn(110) == 1 then
    be:sd("MODELCTRL", "g_d2door", 5, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Flags 111 and 112: doors 8 and 9 were opened by beating enemy group 7. matt04.lua shuts them and clears the flags
-- for a new fight.
if be:FLGisOn(111) == 1 then
    be:sd("MODELCTRL", "g_d2door", 8, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
end
if be:FLGisOn(112) == 1 then
    be:sd("MODELCTRL", "g_d2door", 9, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
end
-- Flags 117 and 118: wall button 0 and wall button 1 are on.
if be:FLGisOn(117) == 1 then
    be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_ONLOOP")
end
if be:FLGisOn(118) == 1 then
    be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
end
if be:FLGisOn(117) == 1 and be:FLGisOn(118) == 1 then
    -- Flag 119 is set when a wall button goes off again, and cleared by matg07.lua. With it on, the two buttons open
    -- door 10, otherwise door 11.
    if be:FLGisOn(119) == 1 then
        be:sd("MODELCTRL", "g_d2door", 10, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_d2door", 11, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
    end
end
-- Door 6 always starts open; matg06.lua shuts it behind the party for the fight with enemy group 6.
be:sd("MODELCTRL", "g_d2door", 6, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
-- Covers the picture in black from the start.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
