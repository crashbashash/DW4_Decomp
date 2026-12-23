-- start.lua
-- Prepares the stage once its files are loaded: places players, doors, traps, buttons, boxes and Girumon, and
-- restores what the stage's flags say is done: fights won, doors open, switches on, boxes and stone gone. On a new
-- visit, told by counter 2, it first clears flags 100 to 299.

-- Texts: the start of the quest and its goal, the warning that HP cannot be recovered here, the failed quest; then
-- two lines spoken by a person, about not getting hit and about HP being half gone.
mswk61067 = "TALKFONT01/font00/I<1>"
mswk61068 = "TALKFONT01/font00/I<2>"
mswk61071 = "TALKFONT01/font00/I<3>"
mswk61072 = "TALKFONT02/font00/I<4>"
mswk61073 = "TALKFONT02/font00/I<5>"
local local_0
funcStartLayerSet()
-- The light setting of the options: unless it is 0, the stage's two lights get these colours.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.1,1.1,0.9>/V<1.1,1.1,0.9>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.23,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- 904 is this dungeon's number in counter 2. If another one stands there, flags 100 to 299 are left over from
-- elsewhere and are cleared.
local local_1 = 904
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
    -- Marks a first entry; on that one first.lua plays the opening scene with a message.
    g_intro = 1
end
-- All doors are placed shut. The last word is the sign on the door: SQ_CLEAR beat the enemies, SQ_BOSS a boss is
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
-- Traps, switched on while a player is in their area: arrow shooters 0 to 3 by matt06.lua, 4 by matt03.lua; damage
-- floors 0 by matt07.lua, 1 to 4 by matt01.lua, 5 to 8 by matt05.lua.
be:sd("MODELCTRL", "g_darrowshotter", 0, "GENERATE", "V<-860,40,-95>/V<0,180,0>")
be:sd("MODELCTRL", "g_darrowshotter", 1, "GENERATE", "V<-945,40,-260>/V<0,90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 2, "GENERATE", "V<-695,40,-180>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 3, "GENERATE", "V<-740,40,-305>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 4, "GENERATE", "V<580,40,-185>/V<0,0,0>")
-- The only floor button of the stage. It is a trap: once it is switched on, hit_g_dbutton1.lua makes it play
-- SQ_SWHIT, a hit box of 150 by 150 around it.
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<160,40,-220>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-940,40,-180>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<-180,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<-150,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<-120,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<-90,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 5, "GENERATE", "V<460,40,75>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 6, "GENERATE", "V<460,40,110>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 7, "GENERATE", "V<460,40,145>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 8, "GENERATE", "V<460,40,180>/V<0,-90,0>")
-- The pharaoh's coffin belongs to the fight with enemy group 5, which matg05.lua starts.
be:sd("MODELCTRL", "g_dpharocoffin", 0, "GENERATE", "V<-60,40,-425>/V<0,0,0>")
-- The two switches that must both be on together to open door 11 (hit_g_dwbutton2.lua).
be:sd("MODELCTRL", "g_dwbutton2", 0, "GENERATE", "V<405,40,-35>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dwbutton2", 1, "GENERATE", "V<405,40,-5>/V<0,-90,0>")
be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<-20,40,-220>/V<0,90,0>")
-- Flags 108 and 109: box groups 1 and 2 are finished. Their boxes are put out only while the flag is off.
for flagNo = 1, 2 do
    if be:FLGisOn(flagNo + 107) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-E%02d", flagNo))
    end
end
-- Flag 115: the breakable stone has been destroyed, so it is not put there again.
if be:FLGisOn(115) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 0, "GENERATE", "V<30,40,-220>/V<0,180,0>")
end
-- Flags 100 to 103: enemy groups 1 to 4 are finished. The doors each group opened stand open again, and their
-- invisible walls let players through.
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
-- Flag 104: enemy group 5 is finished, so the coffin stands open.
if be:FLGisOn(104) == 1 then
    be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_OPEN")
end
-- Flag 105: enemy group 6 is finished, which opened door 7.
if be:FLGisOn(105) == 1 then
    be:sd("MODELCTRL", "g_d2door", 7, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Flag 107: enemy group 8 is finished; door 13 is open and door 12 stays shut. Before that door 12 is open as the way
-- in, until matg08.lua shuts it for the fight.
if be:FLGisOn(107) == 1 then
    be:sd("MODELCTRL", "g_d2door", 13, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_d2door", 12, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
end
-- Flag 110: door 5 has been opened, by a player entering the area of matt02.lua.
if be:FLGisOn(110) == 1 then
    be:sd("MODELCTRL", "g_d2door", 5, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Flags 111 and 112: doors 8 and 9 are open, since enemy group 7 was finished. matt04.lua shuts them and clears the
-- flags, so that the group must be fought again.
if be:FLGisOn(111) == 1 then
    be:sd("MODELCTRL", "g_d2door", 8, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
end
if be:FLGisOn(112) == 1 then
    be:sd("MODELCTRL", "g_d2door", 9, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
end
-- Flags 117 and 118: switch 0 and switch 1 are on. A switch that goes off again clears its flag
-- (off_g_dwbutton2.lua).
if be:FLGisOn(117) == 1 then
    be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_ONLOOP")
end
if be:FLGisOn(118) == 1 then
    be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
end
-- Both switches on. Flag 119: one had gone off again before, and then door 10 is open instead of door 11. matg07.lua
-- shuts door 10 for group 7 and clears the flag.
if be:FLGisOn(117) == 1 and be:FLGisOn(118) == 1 then
    if be:FLGisOn(119) == 1 then
        be:sd("MODELCTRL", "g_d2door", 10, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_d2door", 11, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
    end
end
-- Door 6 is open at every entry; matg06.lua shuts it only for the fight with enemy group 6.
be:sd("MODELCTRL", "g_d2door", 6, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
-- The picture is dark at once, until the stage begins.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
