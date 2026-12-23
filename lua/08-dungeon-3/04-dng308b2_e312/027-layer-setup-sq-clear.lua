-- start.lua
-- Sets up the stage once its files are loaded: light, players, the pad for the Gate Disk, damage floors, doors, map
-- recorders, boxes and walls. The stage's flags keep opened doors open, a powered pad on, and broken walls and
-- finished box groups away; flag 292 brings the map back if a recorder has already shown it.
local local_0
funcStartLayerSet()
-- The stage's two lights get their colours only if the light setting in the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,1.05>/V<1.0,1.1,1.05>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.25,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- At entrance 2 the players stay hidden at first: first.lua then uses the 'trans' entrance. Otherwise they stand
-- ready to walk in.
if be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The security gate, the pad for the Gate Disk; it has no power until enemy group 2 is beaten.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<-140,40,-440>/V<0,0,0>")
-- Two damage floors; matt01.lua switches them on while a player is in their area.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-100,40,240>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<180,40,240>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<60,65,-60>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<0,40,120>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<120,40,120>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<280,40,320>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<-200,65,360>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<0,65,360>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<-340,40,420>/V<0,0,0>")
-- Flag 135: breakable wall 0 is destroyed. Until then the g_dcap objects 0 to 11, flat lids over squares of the floor
-- plan, hide what lies behind it.
if be:FLGisOn(135) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-140,30,-360>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<-140,30,-320>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-180,30,-320>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-180,30,-280>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<-140,30,-280>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<-180,30,-240>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<-180,30,-200>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<-140,30,-200>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<-180,30,-160>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 9, "GENERATE", "V<-140,30,-160>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 10, "GENERATE", "V<-100,30,-160>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 11, "GENERATE", "V<-60,30,-160>/V<0,0,0>")
else
    -- Global for this visit: the lids 0 to 11 are already gone.
    g_dcap = 1
end
-- Flag 136: breakable wall 1 is destroyed. One lid hides the place behind it.
if be:FLGisOn(136) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 12, "GENERATE", "V<420,30,-120>/V<0,0,0>")
end
-- Three recorders: a player who hits one gets the map of this block.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<-100,65,475>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<-180,40,-240>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 2, "GENERATE", "V<260,40,80>/V<0,0,0>")
-- Flags 128 to 134: box groups 1 to 7 are finished. Only the others are put into the stage.
for i = 1, 7 do
    if be:FLGisOn(i + 127) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", i))
    end
end
-- The two breakable walls, unless they were destroyed earlier.
if be:FLGisOn(135) ~= 1 then
    be:sd("MODELCTRL", "g_d3bkwall", 0, "GENERATE", "V<-140,40,-385>/V<0,180,0>")
end
if be:FLGisOn(136) ~= 1 then
    be:sd("MODELCTRL", "g_d3bkwall", 1, "GENERATE", "V<395,40,-120>/V<0,-90,0>")
    -- Wall 1 is shown without its two ends.
    be:sd("MODELCTRL", "g_d3bkwall", 1, "SQ_CUTBOTH")
end
-- Flags 137 and 138: cell walls 0 and 1 are destroyed. Only a hit with the fire element destroys them.
if be:FLGisOn(137) ~= 1 then
    be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<-80,40,-440>/V<0,90,0>")
end
if be:FLGisOn(138) ~= 1 then
    be:sd("MODELCTRL", "g_dcellwall", 1, "GENERATE", "V<-240,40,200>/V<0,90,0>")
end
-- All seven doors show the sign that enemies must be beaten to open them.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 5, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 6, "SQ_CLEAR")
-- Flag 117: enemy group 2 is finished, so the pad has power and g_security allows its use.
if be:FLGisOn(117) == 1 then
    be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
    g_security = 1
end
-- Flag 120: enemy group 5 is finished. Door 0 stands open from the start and its invisible wall lets players pass.
if be:FLGisOn(120) == 1 then
    be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flag 121: enemy group 6 is finished; doors 1 and 2 are open.
if be:FLGisOn(121) == 1 then
    be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Flag 124: enemy group 9 is finished; door 3 is open.
if be:FLGisOn(124) == 1 then
    be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 126: enemy group 11 is finished; doors 4 and 5 are open.
if be:FLGisOn(126) == 1 then
    be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Flag 127: enemy group 12 is finished; door 6 is open.
if be:FLGisOn(127) == 1 then
    be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
end
-- The screen is dark at once, until the stage begins.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 292: a recorder has shown the map. It is put on the screen again, with a cursor for each player in the game.
if be:FLGisOn(292) == 1 then
    if be:MDLisLive("j_map308b2", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map308b2", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
