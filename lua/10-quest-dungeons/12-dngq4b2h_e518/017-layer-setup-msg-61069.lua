-- start.lua
-- Sets up the stage once its files are loaded: texts, light, players, doors, traps, coffins, buttons, boxes and
-- Agumon. The stage's flags, set when an enemy group is beaten or an object destroyed, decide which doors are already
-- open and which boxes, breakable walls, stone and tower are still there.
local local_0
-- Texts for this quest: booster pack obtained, bring it back to its owner, quest failed, Agumon's talk, and three
-- kinds of praise.
mswk61069 = "TALKFONT01/font00/I<2>"
mswk61070 = "TALKFONT01/font00/I<3>"
mswk61071 = "TALKFONT01/font00/I<4>"
mswk61074 = "TALKFONT02/font00/I<5>"
mswk61075 = "TALKFONT02/font00/I<6>"
mswk61087 = "TALKFONT01/font00/I<7>"
mswk61088 = "TALKFONT01/font00/I<8>"
mswk61089 = "TALKFONT01/font00/I<9>"
-- Input off until the stage begins.
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.1,1.1,0.9>/V<1.1,1.1,0.9>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.23,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
be:sd("MODELCTRL", "g_sandfalls", 0, "GENERATE", "V<-220,20,-120>/V<0,0,0>")
-- Each g_d2base stands at the same place as a g_dbasewall, with a pot (g_dpot) close by. What the two models look
-- like is not known.
be:sd("MODELCTRL", "g_d2base", 0, "GENERATE", "V<96,10,-36>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d2base", 1, "GENERATE", "V<96,10,36>/V<0,180,0>")
be:sd("MODELCTRL", "g_d2base", 2, "GENERATE", "V<-96,10,-476>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2base", 3, "GENERATE", "V<-24,10,-476>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbasewall", 0, "GENERATE", "V<96,10,-36>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbasewall", 1, "GENERATE", "V<96,10,36>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbasewall", 2, "GENERATE", "V<-96,10,-476>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbasewall", 3, "GENERATE", "V<-24,10,-476>/V<0,-90,0>")
-- The last value is the sign on a closed door: SQ_CLEAR means beat the enemies, SQ_BUTTON means find the button.
be:sd("MODELCTRL", "g_d2door", 0, "GENERATE", "V<-120,35,400>/V<0,-90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 1, "GENERATE", "V<0,10,0>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 2, "GENERATE", "V<120,10,0>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 3, "GENERATE", "V<-60,10,-60>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 4, "GENERATE", "V<-60,10,-180>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 5, "GENERATE", "V<-120,10,0>/V<0,-90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 6, "GENERATE", "V<-240,10,0>/V<0,-90,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 7, "GENERATE", "V<-60,10,-500>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 8, "GENERATE", "V<-60,10,-980>/V<0,0,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 9, "GENERATE", "V<-60,10,-1180>/V<0,0,0>/SQ_CLEAR")
-- Trap arrow shooters; matt01 to matt04 switch them on while a player is in their area.
be:sd("MODELCTRL", "g_darrowshotter", 0, "GENERATE", "V<25,10,-560>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 1, "GENERATE", "V<25,10,-680>/V<0,-90,0>")
be:sd("MODELCTRL", "g_darrowshotter", 2, "GENERATE", "V<-20,10,-725>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 3, "GENERATE", "V<-80,10,-965>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 4, "GENERATE", "V<-40,10,-965>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 5, "GENERATE", "V<-100,10,-765>/V<0,0,0>")
be:sd("MODELCTRL", "g_darrowshotter", 6, "GENERATE", "V<-15,10,-800>/V<0,-90,0>")
-- Two floor buttons that open door 6 when both are on.
be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<-215,10,-35>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<-215,10,35>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 0, "GENERATE", "V<-280,10,195>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 1, "GENERATE", "V<-260,10,195>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 2, "GENERATE", "V<-180,10,195>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 3, "GENERATE", "V<-160,10,195>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 4, "GENERATE", "V<20,10,155>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 5, "GENERATE", "V<60,10,155>/V<0,0,0>")
-- Damage floors; matt05 and matt06 turn them on while a player is in their area.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-20,10,-620>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<-140,10,-800>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<-100,10,-800>/V<0,0,0>")
-- Pharaoh coffins 0 to 2 are set off when enemy groups 3 to 5 start.
be:sd("MODELCTRL", "g_dpharocoffin", 0, "GENERATE", "V<-300,10,195>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpharocoffin", 1, "GENERATE", "V<-140,10,195>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpharocoffin", 2, "GENERATE", "V<40,10,155>/V<0,0,0>")
-- The four pots mark the spots Minotaru chooses its target from.
be:sd("MODELCTRL", "g_dpot", 0, "GENERATE", "V<105,10,-45>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 1, "GENERATE", "V<105,10,45>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 2, "GENERATE", "V<-105,10,-485>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 3, "GENERATE", "V<-15,10,-485>/V<0,0,0>")
be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-60,10,-1270>/V<0,0,0>")
-- Two wall buttons that open door 8 when both are on.
be:sd("MODELCTRL", "g_dwbutton2", 0, "GENERATE", "V<-115,10,-920>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dwbutton2", 1, "GENERATE", "V<-5,10,-920>/V<0,90,0>")
-- Flags 139, 140, 143 and 144: breakable walls 0 to 3 are destroyed. The g_dcap lids hide what is behind each wall
-- and go with it.
if be:FLGisOn(139) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-20,0,-560>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<20,0,-560>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-20,0,-600>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-20,0,-640>/V<0,0,0>")
end
if be:FLGisOn(140) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<-60,0,-639>/V<0,0,0>")
end
if be:FLGisOn(143) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<-100,0,-680>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<-60,0,-680>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<-20,0,-680>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<20,0,-680>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 9, "GENERATE", "V<-20,0,-720>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 10, "GENERATE", "V<-100,0,-720>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 11, "GENERATE", "V<-100,0,-760>/V<0,0,0>")
end
if be:FLGisOn(144) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 12, "GENERATE", "V<-140,0,-720>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 13, "GENERATE", "V<-140,0,-760>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 14, "GENERATE", "V<-140,0,-800>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 15, "GENERATE", "V<-100,0,-800>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 16, "GENERATE", "V<-60,0,-800>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 17, "GENERATE", "V<-20,0,-800>/V<0,0,0>")
end
be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<-160,10,-10>/V<0,-90,0>")
for i = 1, 4 do
    -- Flags 131 to 134: box groups 1 to 4 are finished, so those boxes are not put out again.
    if be:FLGisOn(i + 130) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-H%02d", i))
    end
end
-- Flag 137: the dark tower is destroyed. While it stands, enemy group 6 keeps coming back.
if be:FLGisOn(137) ~= 1 then
    be:sd("MODELCTRL", "g_d2dktower", 0, "GENERATE", "V<160,10,180>/V<0,0,0>")
end
-- Flag 138: the breakable stone is destroyed.
if be:FLGisOn(138) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 0, "GENERATE", "V<-120,35,-240>/V<0,0,0>")
end
-- The walls themselves, by the same flags as their lids above. SQ_CUTBOTH leaves out both ends of a wall.
if be:FLGisOn(139) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkwall", 0, "GENERATE", "V<-45,10,-560>/V<0,-90,0>")
end
if be:FLGisOn(140) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkwall", 1, "GENERATE", "V<-60,10,-615>/V<0,0,0>/SQ_CUTBOTH")
end
if be:FLGisOn(143) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkwall", 2, "GENERATE", "V<-20,10,-655>/V<0,0,0>/SQ_CUTBOTH")
end
if be:FLGisOn(144) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkwall", 3, "GENERATE", "V<-115,10,-720>/V<0,90,0>")
end
-- Flag 135: both floor buttons were pressed. They stay lit, and door 6 is open without its invisible wall.
if be:FLGisOn(135) == 1 then
    be:sd("MODELCTRL", "g_dbutton2", -1, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_d2door", 6, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton2", -1, "SQ_POWERON")
end
-- Flag 136: both wall buttons were pressed. They stay lit, but door 8 is not opened again here.
if be:FLGisOn(136) == 1 then
    be:sd("MODELCTRL", "g_dwbutton2", -1, "SQ_ONLOOP")
end
-- Flag 121: enemy group 2 is finished, so door 0 is open.
if be:FLGisOn(121) == 1 then
    be:sd("MODELCTRL", "g_d2door", 0, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flags 122, 123 and 124: enemy groups 3, 4 and 5 are finished, so their coffins are already open.
if be:FLGisOn(122) == 1 then
    be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_OPEN")
end
if be:FLGisOn(123) == 1 then
    be:sd("MODELCTRL", "g_dpharocoffin", 1, "SQ_OPEN")
end
if be:FLGisOn(124) == 1 then
    be:sd("MODELCTRL", "g_dpharocoffin", 2, "SQ_OPEN")
end
-- Flag 126: enemy group 7 is finished, so doors 2 and 5 are open.
if be:FLGisOn(126) == 1 then
    be:sd("MODELCTRL", "g_d2door", 2, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d2door", 5, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Flag 129: enemy group 10 is finished, so door 7 is open.
if be:FLGisOn(129) == 1 then
    be:sd("MODELCTRL", "g_d2door", 7, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Doors 1, 3 and 4 always begin open. They shut only when the fights with groups 7 (door 1) and 8 (doors 3 and 4)
-- start.
be:sd("MODELCTRL", "g_d2door", 1, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d2door", 3, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d2door", 4, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- The picture begins dark; first.lua fades it in.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
