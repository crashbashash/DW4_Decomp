-- start.lua
-- Sets up the desert canyon once its files are loaded: places the players, plants, rocks, cannons, buttons, control
-- towers and gates, and starts the sound. What was opened earlier stands open: the scorpion gates (flag 50, enemy
-- group 11 beaten) and the boss gate (flag 55, all four buttons pressed).
funcStartLayerSet()
-- Lighting for when the light setting of the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.2,1.0,1.1>/V<1.2,1.0,1.1>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.16,0.18>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
-- The areas on the ground stay dead until the players have come in.
be:sd("MATCTRL", nil, -1, "PAUSE")
funcPlayerSet()
-- Entrance 2 is arrival by gate transfer: the players stay hidden until they appear on the pad one by one.
if be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
end
-- Attack cactuses, numbers 2 to 5. Numbers 0 and 1 are not placed here.
be:sd("MODELCTRL", "g_atcksabtnz02", 2, "GENERATE", "V<555,60,350>/V<0,0,0>")
be:sd("MODELCTRL", "g_atcksabtnz02", 3, "GENERATE", "V<545,60,350>/V<0,0,0>")
be:sd("MODELCTRL", "g_atcksabtnz02", 4, "GENERATE", "V<585,110,-305>/V<0,0,0>")
be:sd("MODELCTRL", "g_atcksabtnz02", 5, "GENERATE", "V<565,110,11>/V<0,0,0>")
be:sd("MODELCTRL", "g_bossgatez02", 0, "GENERATE", "V<-246.25,110,-246.25>/V<0,225,0>")
be:sd("MODELCTRL", "g_bossymbolz02", 0, "GENERATE", "V<215,62.5,375>/V<0,0,0>")
be:sd("MODELCTRL", "g_bossymbolz02", 1, "GENERATE", "V<425,110,-155>/V<0,90,0>")
be:sd("MODELCTRL", "g_bossymbolz02", 2, "GENERATE", "V<425,110,-125>/V<0,90,0>")
be:sd("MODELCTRL", "g_bossymbolz02", 3, "GENERATE", "V<-317.5,110,-277.5>/V<0,-135,0>")
be:sd("MODELCTRL", "g_bossymbolz02", 4, "GENERATE", "V<-277.5,110,-317.5>/V<0,-135,0>")
be:sd("MODELCTRL", "g_bush01z02", 0, "GENERATE", "V<215,60,465>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 1, "GENERATE", "V<215,60,455>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 2, "GENERATE", "V<285,60,425>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 3, "GENERATE", "V<425,60,435>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 4, "GENERATE", "V<525,60,445>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 5, "GENERATE", "V<525,60,435>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 6, "GENERATE", "V<525,60,425>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 7, "GENERATE", "V<545,60,405>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 8, "GENERATE", "V<555,60,405>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 9, "GENERATE", "V<555,60,415>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 10, "GENERATE", "V<545,60,375>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 11, "GENERATE", "V<545,60,295>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 12, "GENERATE", "V<535,60,255>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 13, "GENERATE", "V<545,60,245>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 14, "GENERATE", "V<555,60,245>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 15, "GENERATE", "V<615,90,105>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 16, "GENERATE", "V<565,80,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 17, "GENERATE", "V<615,100,35>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 18, "GENERATE", "V<575,110,-315>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush02z02", 0, "GENERATE", "V<535,60,435>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush02z02", 1, "GENERATE", "V<555,60,395>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush02z02", 2, "GENERATE", "V<545,60,275>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush02z02", 3, "GENERATE", "V<555,60,275>/V<0,0,0>")
-- Flag 49 on: four more cannons, for the fight with enemy group 11 between the scorpion gates. No script of this
-- stage sets it.
if be:FLGisOn(49) == 1 then
    be:sd("MODELCTRL", "g_cannon01", 0, "GENERATE", "V<335,110,-175>/V<0,90,0>")
    be:sd("MODELCTRL", "g_cannon01", 1, "GENERATE", "V<335,110,-105>/V<0,90,0>")
    be:sd("MODELCTRL", "g_cannon01", 2, "GENERATE", "V<285,110,-175>/V<0,90,0>")
    be:sd("MODELCTRL", "g_cannon01", 3, "GENERATE", "V<285,110,-105>/V<0,90,0>")
end
-- Cannons 4 to 9 are off at first; areas on the ground switch them on in pairs when a player comes.
be:sd("MODELCTRL", "g_cannon01", 4, "GENERATE", "V<-15,110,-65>/V<0,180,0>")
be:sd("MODELCTRL", "g_cannon01", 5, "GENERATE", "V<-5,110,-65>/V<0,180,0>")
be:sd("MODELCTRL", "g_cannon01", 6, "GENERATE", "V<-165,110,25>/V<0,90,0>")
be:sd("MODELCTRL", "g_cannon01", 7, "GENERATE", "V<-165,110,35>/V<0,90,0>")
be:sd("MODELCTRL", "g_cannon01", 8, "GENERATE", "V<-205,110,-355>/V<0,-90,0>")
be:sd("MODELCTRL", "g_cannon01", 9, "GENERATE", "V<-205,110,-345>/V<0,-90,0>")
be:sd("MODELCTRL", "g_cannon01", 10, "GENERATE", "V<545,60,325>/V<0,0,0>")
be:sd("MODELCTRL", "g_cannon01", 11, "GENERATE", "V<555,60,325>/V<0,0,0>")
be:sd("MODELCTRL", "g_cannon02", 0, "GENERATE", "V<430,110,-140>/V<0,90,0>")
be:sd("MODELCTRL", "g_cannon02", 1, "GENERATE", "V<480,60,260>/V<0,90,0>")
be:sd("MODELCTRL", "g_cannon02", 2, "GENERATE", "V<480,60,300>/V<0,90,0>")
be:sd("MODELCTRL", "g_cannon02", 3, "GENERATE", "V<480,60,340>/V<0,90,0>")
be:sd("MODELCTRL", "g_cannon02", 4, "GENERATE", "V<480,60,380>/V<0,90,0>")
-- The passage that the lever behind the breakable wall moves.
be:sd("MODELCTRL", "g_movepass02z02", 0, "GENERATE", "V<332.5,60,340>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 0, "GENERATE", "V<525,60,455>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 1, "GENERATE", "V<555,60,455>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 2, "GENERATE", "V<525,60,415>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 3, "GENERATE", "V<545,60,395>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 4, "GENERATE", "V<545,60,370>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 5, "GENERATE", "V<555,60,370>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 6, "GENERATE", "V<535,60,335>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 7, "GENERATE", "V<545,60,315>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 8, "GENERATE", "V<555,60,315>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 9, "GENERATE", "V<545,60,285>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 10, "GENERATE", "V<555,60,285>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 11, "GENERATE", "V<545,60,455>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock02z02", 0, "GENERATE", "V<200,60,460>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock02z02", 1, "GENERATE", "V<530,60,400>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock02z02", 2, "GENERATE", "V<530,60,360>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock02z02", 3, "GENERATE", "V<530,60,320>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock02z02", 4, "GENERATE", "V<530,60,280>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock02z02", 5, "GENERATE", "V<530,60,240>/V<0,0,0>")
-- The four buttons of the boss gate.
be:sd("MODELCTRL", "g_sbutton", 0, "GENERATE", "V<-305,110,-305>/V<0,0,0>")
be:sd("MODELCTRL", "g_sbutton", 1, "GENERATE", "V<-325,110,-305>/V<0,0,0>")
be:sd("MODELCTRL", "g_sbutton", 2, "GENERATE", "V<-305,110,-325>/V<0,0,0>")
be:sd("MODELCTRL", "g_sbutton", 3, "GENERATE", "V<-325,110,-325>/V<0,0,0>")
be:sd("MODELCTRL", "g_scorpiongatez02", 0, "GENERATE", "V<375,110,-140>/V<0,90,0>")
be:sd("MODELCTRL", "g_scorpiongatez02", 1, "GENERATE", "V<166.25,110,-140>/V<0,90,0>")
-- The pad for the Gate Disk.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<-260,110,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
-- The breakable wall in front of the lever.
be:sd("MODELCTRL", "g_wall01z02", 0, "GENERATE", "V<167,60,441>/V<0,0,0>")
-- No script of this stage asks for flag 0.
be:FLGset(0, 1)
-- Places the three recorders that give messages.
be:DMsetLua("startnpc.lua")
be:DMrun()
-- Flag 48: the lever can still be used. It is set at each visit; the lever clears it when it moves the passage.
be:FLGset(48, 1)
-- Group 11 not beaten yet: scorpion gate 0 is open and gate 1 shut. Gate 0 shuts when all players stand in the area
-- there.
if be:FLGisOn(50) == 0 then
    be:sd("MODELCTRL", "g_scorpiongatez02", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitscorpiongatez020", 0, "OFFHIT")
end
-- Group 11 beaten: both scorpion gates stay open.
if be:FLGisOn(50) == 1 then
    be:sd("MODELCTRL", "g_scorpiongatez02", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_scorpiongatez02", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitscorpiongatez020", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "hitscorpiongatez021", 0, "OFFHIT")
end
-- The four control towers. Breaking them sets flags 51 to 54, and only then do the boss gate's buttons get power. Not
-- needed once the gate is open.
if be:FLGisOn(55) == 0 then
    be:sd("MODELCTRL", "g_ctower01z02", 0, "GENERATE", "V<-35,10,185>/V<0,0,0>")
    be:sd("MODELCTRL", "g_ctower02z02", 0, "GENERATE", "V<-365,10,145>/V<0,0,0>")
    be:sd("MODELCTRL", "g_ctower03z02", 0, "GENERATE", "V<-515,10,-155>/V<0,0,0>")
    be:sd("MODELCTRL", "g_ctower04z02", 0, "GENERATE", "V<85,10,-335>/V<0,0,0>")
end
-- The boss gate was opened earlier: it stands open, and its buttons stay lit.
if be:FLGisOn(55) == 1 then
    be:sd("MODELCTRL", "g_bossgatez02", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitbossgatez02", 0, "OFFHIT")
end
if be:FLGisOn(55) == 1 then
    be:sd("MODELCTRL", "g_sbutton", 0, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_sbutton", 1, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_sbutton", 2, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_sbutton", 3, "SQ_ONLOOP")
end
-- These cannons and the attack cactuses work from the start.
be:sd("MODELCTRL", "g_cannon01", 10, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 11, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon02", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon02", 1, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon02", 2, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon02", 3, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon02", 4, "SQ_POWERON")
-- Cactuses 0 and 1 get the message too, though they are not placed above.
be:sd("MODELCTRL", "g_atcksabtnz02", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_atcksabtnz02", 1, "SQ_POWERON")
be:sd("MODELCTRL", "g_atcksabtnz02", 2, "SQ_POWERON")
be:sd("MODELCTRL", "g_atcksabtnz02", 3, "SQ_POWERON")
be:sd("MODELCTRL", "g_atcksabtnz02", 4, "SQ_POWERON")
be:sd("MODELCTRL", "g_atcksabtnz02", 5, "SQ_POWERON")
be:sd("SOUND", nil, -1, "PLAY", "ST_DRYLA")
be:sd("SOUND", nil, -1, "PLAY", "AM_DESER")
-- The picture begins black.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
