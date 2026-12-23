-- start.lua
-- Sets up the stage when its files are loaded, before first.lua: lights, players, rocks, bushes, torches, barrel
-- launchers, the Gate Disk pad and the two gates of the boss fight. Gate 0 starts open; gate 1 is open only if flag
-- 66 is on, which is set when enemy group 38, started with the boss Blossomon, is finished.
funcStartLayerSet()
-- Light mode is a setting of the options. Any value but 0 gives two lights of the stage other colours.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.2,1.15,1.2>/V<1.2,1.15,1.2>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.2,0.35>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
-- All areas on the ground stop working for now. They are not restarted in this script.
be:sd("MATCTRL", nil, -1, "PAUSE")
funcPlayerSet()
-- The number is the entrance the party came through. At 2 and 4 the players start hidden; why is not shown here.
if be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
elseif be:PLAYERgetPos() == 4 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    -- The same sequence once more, one frame later. Why it is sent twice is not known.
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
end
-- Boss symbols; they can be broken, as can the bushes, rocks and torches below.
be:sd("MODELCTRL", "g_bossymbolz01", 0, "GENERATE", "V<65,72.2,486>/V<0,180,0>")
be:sd("MODELCTRL", "g_bossymbolz01", 1, "GENERATE", "V<15,72.2,486>/V<0,180,0>")
be:sd("MODELCTRL", "g_bossymbolz01", 2, "GENERATE", "V<-85,72.2,616>/V<0,180,0>")
be:sd("MODELCTRL", "g_bossymbolz01", 3, "GENERATE", "V<-145,72.2,616>/V<0,180,0>")
-- The two gates of the boss fight. Their state is set further down, by flag 66.
be:sd("MODELCTRL", "g_brossgatez01", 0, "GENERATE", "V<19.593,77.5,-300>/V<0,180,0>")
be:sd("MODELCTRL", "g_brossgatez01", 1, "GENERATE", "V<121.751,77.5,-300>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z01", 0, "GENERATE", "V<255,58,95>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z01", 1, "GENERATE", "V<245,58,95>/V<0,90,0>")
be:sd("MODELCTRL", "g_bush01z01", 2, "GENERATE", "V<5,72,335>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z01", 3, "GENERATE", "V<-5,71.875,325>/V<0,270,0>")
be:sd("MODELCTRL", "g_bush01z01", 4, "GENERATE", "V<-295,71.875,335>/V<0,90,0>")
be:sd("MODELCTRL", "g_bush01z01", 5, "GENERATE", "V<-285,71.875,335>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z01", 6, "GENERATE", "V<-275,71.875,335>/V<0,270,0>")
be:sd("MODELCTRL", "g_bush01z01", 7, "GENERATE", "V<-275,71.875,325>/V<0,90,0>")
be:sd("MODELCTRL", "g_bush01z01", 8, "GENERATE", "V<-265,71.875,315>/V<0,180,0>")
be:sd("MODELCTRL", "g_bush01z01", 9, "GENERATE", "V<-35,118.75,15>/V<0,90,0>")
be:sd("MODELCTRL", "g_bush01z01", 10, "GENERATE", "V<-35,118.75,5>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z01", 11, "GENERATE", "V<-115,137.5,95>/V<0,180,0>")
be:sd("MODELCTRL", "g_bush01z01", 12, "GENERATE", "V<-125,137.5,95>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z01", 13, "GENERATE", "V<-413.5,93.6,535>/V<0,90,0>")
be:sd("MODELCTRL", "g_bush01z01", 14, "GENERATE", "V<-423.5,93.6,535>/V<0,270,0>")
be:sd("MODELCTRL", "g_bush01z01", 15, "GENERATE", "V<-413,97.6,578>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z01", 16, "GENERATE", "V<-411,97.5,568>/V<0,90,0>")
be:sd("MODELCTRL", "g_rock01z01", 0, "GENERATE", "V<255,57.5,85>/V<0,180,0>")
be:sd("MODELCTRL", "g_rock01z01", 1, "GENERATE", "V<245,58,85>/V<0,-90,0>")
be:sd("MODELCTRL", "g_rock01z01", 2, "GENERATE", "V<255,57.5,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z01", 3, "GENERATE", "V<245,58,55>/V<0,270,0>")
be:sd("MODELCTRL", "g_rock01z01", 4, "GENERATE", "V<-275,86,555>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z01", 5, "GENERATE", "V<-275,86,545>/V<0,180,0>")
be:sd("MODELCTRL", "g_rock01z01", 6, "GENERATE", "V<-295,86,535>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z01", 7, "GENERATE", "V<-285,86,535>/V<0,180,0>")
be:sd("MODELCTRL", "g_rock01z01", 8, "GENERATE", "V<-295,71.5,325>/V<0,270,0>")
be:sd("MODELCTRL", "g_rock01z01", 9, "GENERATE", "V<-285,71.5,325>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z01", 10, "GENERATE", "V<-275,71.5,315>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z01", 11, "GENERATE", "V<-65,124,5>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z01", 12, "GENERATE", "V<-65,124,15>/V<0,270,0>")
be:sd("MODELCTRL", "g_rock01z01", 13, "GENERATE", "V<-115,138,65>/V<0,90,0>")
be:sd("MODELCTRL", "g_rock01z01", 14, "GENERATE", "V<-125,138,65>/V<0,270,0>")
be:sd("MODELCTRL", "g_rock02z01", 0, "GENERATE", "V<250,57.5,70>/V<0,180,0>")
be:sd("MODELCTRL", "g_rock02z01", 1, "GENERATE", "V<-290,86,550>/V<0,270,0>")
be:sd("MODELCTRL", "g_rock02z01", 2, "GENERATE", "V<-50.5,120.1,10>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock02z01", 3, "GENERATE", "V<-120,138,80>/V<0,180,0>")
-- The pad for the Gate Disk. matx01.lua switches it on when all living players stand on it.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "SQ_POWERON/V<-410,80,340>/V<0,45,0>")
be:sd("MODELCTRL", "g_torchz01", 0, "GENERATE", "V<-55,72.172,565>/V<0,0,0>")
be:sd("MODELCTRL", "g_torchz01", 1, "GENERATE", "V<-175,72.145,565>/V<0,0,0>")
-- A wall that players can break.
be:sd("MODELCTRL", "g_wall02z01", 0, "GENERATE", "V<-115.468,60,265.312>/V<0,0,0>")
-- Two barrel launchers. matf00.lua makes them work while a player is in their area.
be:sd("MODELCTRL", "g_barrelshotz01", 0, "GENERATE", "V<32.5,118,17.5>/V<0,90,0>")
be:sd("MODELCTRL", "g_barrelshotz01", 1, "GENERATE", "V<32.5,118,33>/V<0,90,0>")
-- No script of this stage asks for flag 0; what it stands for is not known.
be:FLGset(0, 1)
-- Places the two recorders, which give a message when a player hits them.
be:DMsetLua("startnpc.lua")
be:DMrun()
-- Flag 66 off: group 38 is not beaten yet. Gate 0 is open and can be passed, gate 1 is blocked by its invisible wall.
if be:FLGisOn(66) == 0 then
    be:sd("MODELCTRL", "g_brossgatez01", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitbrossgatez010", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "hitbrossgatez011", 0, "ONHIT")
end
-- Flag 66 on: group 38 was beaten earlier, so both gates are open from the start.
if be:FLGisOn(66) == 1 then
    be:sd("MODELCTRL", "g_brossgatez01", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_brossgatez01", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitbrossgatez010", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "hitbrossgatez011", 0, "OFFHIT")
end
-- Two sounds of the stage. What ST_DEATH is and why it is played here is not known.
be:sd("SOUND", nil, -1, "PLAY", "ST_DEATH")
be:sd("SOUND", nil, -1, "PLAY", "AM_VALLE")
-- The picture is made dark at once (0 frames).
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
