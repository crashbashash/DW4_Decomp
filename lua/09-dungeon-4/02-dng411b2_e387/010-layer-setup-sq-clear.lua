-- start.lua
-- Sets up the block when the stage begins: light, players, doors, damage floors, recorders, boxes, the breakable wall
-- and the security gate. The stage's flags decide which doors are already open (their enemy groups are finished),
-- what is already broken or uncovered, and whether the map is shown.
local local_0
funcStartLayerSet()
-- Colours of the stage's two lights, set only when the light setting of the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.9,1.0,0.9>/V<1.0,0.9,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.18,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- Entrance 2 is the 'trans' arrival: the players stay hidden until first.lua lets them appear. At other entrances
-- they wait to walk in.
if be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The six doors, 0 to 5. All start closed; each opens when its enemy group is finished.
be:sd("MODELCTRL", "g_d4door", 0, "GENERATE", "V<280,40,-300>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 1, "GENERATE", "V<220,40,40>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 2, "GENERATE", "V<-340,40,80>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 3, "GENERATE", "V<0,40,-60>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 4, "GENERATE", "V<-160,40,-100>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 5, "GENERATE", "V<-240,40,-260>/V<0,90,0>")
-- Damage floors: 0 and 1, 2 to 5, and 6 to 9 are three sets, switched on by matt01, matt02 and matt03 while a player
-- is in their area.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<200,40,220>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<240,40,220>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<-100,40,220>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<-60,40,220>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<-60,40,180>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 5, "GENERATE", "V<-60,40,140>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 6, "GENERATE", "V<-420,40,20>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 7, "GENERATE", "V<-420,40,-20>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 8, "GENERATE", "V<-420,40,-60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 9, "GENERATE", "V<-420,40,-100>/V<0,-90,0>")
-- The pad where the Gate Disk is used.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<320,40,200>/V<0,0,0>")
-- Flag 133: the breakable wall is destroyed. Until then two g_dcap objects, flat lids over one floor square each,
-- hide what is behind it.
if be:FLGisOn(133) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<100,30,-340>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<140,30,-340>/V<0,0,0>")
end
-- Flag 189: a player has already been in the area of matt04.lua, which takes these four lids away. Until then they
-- hide four neighbouring squares.
if be:FLGisOn(189) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-260,30,60>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-260,30,20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<-220,30,20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<-180,30,20>/V<0,0,0>")
end
-- Two dungeon recorders; talking to one shows the map of this block.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<-175,40,185>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<-500,40,220>/V<0,0,0>")
-- Flags 129 to 132: box groups 1 to 4 are finished. Only groups that are not finished are put there.
for i = 1, 4 do
    if be:FLGisOn(i + 128) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", i))
    end
end
-- The breakable wall itself, unless it is destroyed. SQ_CUTLEFT leaves out its left end.
if be:FLGisOn(133) ~= 1 then
    be:sd("MODELCTRL", "g_d4bkwall", 0, "GENERATE", "V<75,40,-340>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_d4bkwall", 0, "SQ_CUTLEFT")
end
-- SQ_CLEAR puts the sign on a closed door that says the enemies must be beaten to open it.
be:sd("MODELCTRL", "g_d4door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 5, "SQ_CLEAR")
-- Flag 117: enemy group 1 is finished. Door 0 is open from the start and its invisible wall lets players through; the
-- doors below work the same way.
if be:FLGisOn(117) == 1 then
    be:sd("MODELCTRL", "g_d4door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flag 119: enemy group 3 is finished; door 1 is open.
if be:FLGisOn(119) == 1 then
    be:sd("MODELCTRL", "g_d4door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
end
-- Flag 121: enemy group 5 is finished; it opens two doors, 3 and 4.
if be:FLGisOn(121) == 1 then
    be:sd("MODELCTRL", "g_d4door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Flag 123: enemy group 7 is finished; door 2 is open.
if be:FLGisOn(123) == 1 then
    be:sd("MODELCTRL", "g_d4door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Flag 127: enemy group 11 is finished; door 5 is open.
if be:FLGisOn(127) == 1 then
    be:sd("MODELCTRL", "g_d4door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
-- Tells matc01.lua that the security gate is switched on, so that its pad works.
g_security = 1
-- The screen is dark at once; first.lua opens the stage afterwards.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 292: a recorder has already shown the map of this floor. The map and a cursor for each player are then there
-- from the start.
if be:FLGisOn(292) == 1 then
    if be:MDLisLive("j_map411b2", 0) == 0 then
        -- These steps are only put on a scene's list; no DMrun follows here, so they wait for a later script to start
        -- the scene.
        be:DMsetSD("MODELCTRL", "j_map411b2", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
