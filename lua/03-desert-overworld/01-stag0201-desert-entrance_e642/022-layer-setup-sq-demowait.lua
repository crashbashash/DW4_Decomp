-- start.lua
-- Sets up the stage once its files are loaded: players, bushes, rocks, cannons, train gates, lever, recorders,
-- sounds. The Dark Tower appears only while flag 498 is off (it is set when the tower falls). With flag 493 on (the
-- lever was hit on an earlier visit), the lever is already switched on and the moving passage open.
funcStartLayerSet()
-- The light setting of the options: any value but 0 gives the stage's two lights other colours.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.2,1.0,1.1>/V<1.2,1.0,1.1>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.16,0.18>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
-- The areas on the ground stay dead until the players have come in; first.lua restarts them after the entrance scene.
be:sd("MATCTRL", nil, -1, "PAUSE")
funcPlayerSet()
-- By entrance: at 0, 2 and 5 the players are hidden at first, because first.lua brings them in with an entrance (0 is
-- the usual one).
if be:PLAYERgetPos() == 0 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
elseif be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
elseif be:PLAYERgetPos() == 4 then
    -- At the other entrances they stand there from the start. The sequence is sent again one frame later; why is not
    -- known.
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
elseif be:PLAYERgetPos() == 5 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
end
be:sd("MODELCTRL", "g_bossymbolz02", 0, "GENERATE", "V<15,220,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_bossymbolz02", 1, "GENERATE", "V<-25,200,-325>/V<0,0,0>")
be:sd("MODELCTRL", "g_bossymbolz02", 2, "GENERATE", "V<25,200,-325>/V<0,0,0>")
be:sd("MODELCTRL", "g_bossymbolz02", 3, "GENERATE", "V<55,200,-295>/V<0,-90,0>")
be:sd("MODELCTRL", "g_bush01z02", 0, "GENERATE", "V<-325,250,-285>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 1, "GENERATE", "V<-405,250,-85>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 2, "GENERATE", "V<-425,230,95>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 3, "GENERATE", "V<-415,230,105>/V<0,90,0>")
be:sd("MODELCTRL", "g_bush01z02", 4, "GENERATE", "V<-255,200,35>/V<0,180,0>")
be:sd("MODELCTRL", "g_bush01z02", 5, "GENERATE", "V<-415,210,215>/V<0,270,0>")
be:sd("MODELCTRL", "g_bush01z02", 6, "GENERATE", "V<-85,220,225>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 7, "GENERATE", "V<45,220,145>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 8, "GENERATE", "V<-175,210,-285>/V<0,90,0>")
be:sd("MODELCTRL", "g_bush01z02", 9, "GENERATE", "V<-165,210,-285>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 10, "GENERATE", "V<-95,210,-325>/V<0,270,0>")
be:sd("MODELCTRL", "g_bush01z02", 11, "GENERATE", "V<-65,200,-335>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 12, "GENERATE", "V<-65,200,-325>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush01z02", 13, "GENERATE", "V<-55,200,-325>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush02z", 0, "GENERATE", "V<-315,250,-295>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush02z", 1, "GENERATE", "V<-425,230,65>/V<0,0,0>")
be:sd("MODELCTRL", "g_bush02z", 2, "GENERATE", "V<-225,200,235>/V<0,0,0>")
be:sd("MODELCTRL", "g_cannon01", 0, "GENERATE", "V<185,220,-325>/V<0,-90,0>")
be:sd("MODELCTRL", "g_cannon01", 1, "GENERATE", "V<185,220,-315>/V<0,-90,0>")
be:sd("MODELCTRL", "g_rock01z02", 0, "GENERATE", "V<-375,250.5,-185>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 1, "GENERATE", "V<-405,250.5,-95>/V<0,90,0>")
be:sd("MODELCTRL", "g_rock01z02", 2, "GENERATE", "V<-365,250.5,-85>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 3, "GENERATE", "V<-435,230.5,95>/V<0,270,0>")
be:sd("MODELCTRL", "g_rock01z02", 4, "GENERATE", "V<-415,230.5,115>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 5, "GENERATE", "V<-235,200.5,245>/V<0,180,0>")
be:sd("MODELCTRL", "g_rock01z02", 6, "GENERATE", "V<-175,200.5,165>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 7, "GENERATE", "V<-55,220,195>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 8, "GENERATE", "V<5.252,220.5,35>/V<0,180,0>")
be:sd("MODELCTRL", "g_rock01z02", 9, "GENERATE", "V<-305,250.5,-315>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 10, "GENERATE", "V<-305,250.5,-305>/V<0,270,0>")
be:sd("MODELCTRL", "g_rock01z02", 11, "GENERATE", "V<-175,210.5,-295>/V<0,90,0>")
be:sd("MODELCTRL", "g_rock01z02", 12, "GENERATE", "V<-165,210.5,-295>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 13, "GENERATE", "V<-105,210.5,-335>/V<0,270,0>")
be:sd("MODELCTRL", "g_rock01z02", 14, "GENERATE", "V<-105,210.5,-325>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock01z02", 15, "GENERATE", "V<-95,210.5,-335>/V<0,90,0>")
-- The copies 16 to 18 of this rock are not placed by this file.
be:sd("MODELCTRL", "g_rock01z02", 19, "GENERATE", "V<35,210.5,364.533>/V<0,270,0>")
be:sd("MODELCTRL", "g_rock02z02", 0, "GENERATE", "V<-430,230,110>/V<0,0,0>")
be:sd("MODELCTRL", "g_rock02z02", 1, "GENERATE", "V<-410,210,230>/V<0,0,0>")
-- The moving passage that the lever sets going.
be:sd("MODELCTRL", "g_movepass01z02", 0, "GENERATE", "V<328.75,221.25,-320>/V<0,0,0>")
-- The pad for the Gate Disk, already powered; matx01.lua runs it.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<-175,190,265>/V<0,0,0>")
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
-- The two train gates; matz02.lua is the exit there.
be:sd("MODELCTRL", "g_traingatez02", 0, "GENERATE", "V<539,210,-318>/V<0,0,0>")
be:sd("MODELCTRL", "g_traingatez02", 1, "GENERATE", "V<589,210,-323>/V<0,180,0>")
be:sd("MODELCTRL", "g_lever01z02", 0, "GENERATE", "V<92.5,230,182.5>/V<0,-135,0>")
-- No script of this stage asks for flag 0.
be:FLGset(0, 1)
-- Places the two recorders the players can talk to.
be:DMsetLua("startnpc.lua")
be:DMrun()
-- Flag 493: the lever has been hit before, so it shows as switched on.
if be:FLGisOn(493) == 1 then
    be:sd("MODELCTRL", "g_lever01z02", 0, "SQ_SILENTON")
end
-- Flag 46: the lever still works. The hit that sets the passage going clears it, so that this happens once per visit.
be:FLGset(46, 1)
be:sd("MODELCTRL", "g_cannon01", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 1, "SQ_POWERON")
-- Flag 498: the Dark Tower has been destroyed and does not come back.
if be:FLGisOn(498) == 0 then
    be:sd("MODELCTRL", "g_darktower", 0, "GENERATE", "V<0,200,-340>/V<0,0,0>")
else
end
-- Flag 493 again: the passage is already open and its invisible wall can be passed.
if be:FLGisOn(493) == 1 then
    be:sd("MODELCTRL", "g_movepass01z02", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitmovepass01z02", 0, "OFFHIT")
end
-- The tunnel needs no switch here: it is on and passable at every visit.
be:sd("MODELCTRL", "g_tunnel02z02", 0, "SQ_SILENTON")
be:sd("HITLANDMODEL", "hittunnel02z02", 0, "OFFHIT")
be:sd("SOUND", nil, -1, "PLAY", "ST_DRYLA")
be:sd("SOUND", nil, -1, "PLAY", "AM_DESER")
-- The picture begins black; first.lua makes it light.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
