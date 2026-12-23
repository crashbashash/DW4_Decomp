-- start.lua
-- Sets up the stage once its files are loaded: light, players, doors, healing place, damage floors, recorders and box
-- groups. Stage flags keep opened doors open and broken walls away, and flag 293 (the map of this floor has been
-- shown) brings back the map.
local local_0
funcStartLayerSet()
-- Colours of the stage's two lights, set only when the light setting of the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,1.05>/V<1.0,1.1,1.05>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.25,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- At entrance 1 the players stay hidden for now: first.lua brings them in there by an entrance routine of its own.
if be:PLAYERgetPos() == 1 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The healing place that heals everything, worked by matc02.lua.
be:sd("MODELCTRL", "g_dallhealbase", 0, "GENERATE", "V<-680,10,-240>/V<0,0,0>")
be:sd("MODELCTRL", "g_dallhealeffect", 0, "GENERATE", "V<-680,10,-240>/V<0,0,0>")
-- The nine doors of the stage, copies 0 to 8. The invisible wall in door 0 is doorwall01, in door 1 doorwall02, and
-- so on.
be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<380,10,120>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<380,10,200>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<0,10,460>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<-200,10,180>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<-580,35,240>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<-480,35,140>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<-760,10,340>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<-680,10,-300>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 8, "GENERATE", "V<-680,10,-500>/V<0,0,0>")
-- Two damage floors; matt01.lua and matt02.lua switch them on while a player is in their area.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<80,10,495>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<-120,10,385>/V<0,-90,0>")
-- The pad for the Gate Disk, and the return gate.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<620,10,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-680,10,-590>/V<0,0,0>")
-- Flag 170: the breakable wall g_d3bkwall has been destroyed. Until then this g_dcap object, a flat lid, lies beside
-- it; it goes with the wall.
if be:FLGisOn(170) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-600,0,560>/V<0,0,0>")
end
-- Two recorders. Talking to one shows the map of this floor.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<-200,10,85>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<-620,10,-120>/V<0,90,0>")
-- Box groups 1 to 12: flags 158 to 169 say which are already opened, and those are not put up again.
for i = 1, 12 do
    if be:FLGisOn(i + 157) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", i))
    end
end
if be:FLGisOn(170) ~= 1 then
    be:sd("MODELCTRL", "g_d3bkwall", 0, "GENERATE", "V<-575,10,560>/V<0,90,0>")
    -- The breakable wall is shown with both of its ends left out.
    be:sd("MODELCTRL", "g_d3bkwall", 0, "SQ_CUTBOTH")
end
-- Flags 171 and 172: g_dcellwall 0 and 1 have been destroyed (set by ded_g_dcellwall.lua). Only a hit with the fire
-- element does that.
if be:FLGisOn(171) ~= 1 then
    be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<180,10,320>/V<0,-90,0>")
end
if be:FLGisOn(172) ~= 1 then
    be:sd("MODELCTRL", "g_dcellwall", 1, "GENERATE", "V<-700,10,440>/V<0,-90,0>")
end
-- The sign on a closed door: SQ_CLEAR means beat the enemies, SQ_BOSS on door 7 that the boss is behind it.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 5, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 6, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 7, "SQ_BOSS")
be:sd("MODELCTRL", "g_d3door", 8, "SQ_CLEAR")
-- Flag 139: enemy group 1 is beaten. Doors 0 and 1 are open already, without the opening being played, and can be
-- passed.
if be:FLGisOn(139) == 1 then
    be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
end
-- Flag 146: enemy group 8 is beaten, door 2 stays open.
if be:FLGisOn(146) == 1 then
    be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Flag 147: enemy group 9 is beaten, door 3 stays open.
if be:FLGisOn(147) == 1 then
    be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 150: enemy group 12 is beaten, doors 4 and 5 stay open.
if be:FLGisOn(150) == 1 then
    be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Flag 153: enemy group 15 is beaten, door 6 stays open.
if be:FLGisOn(153) == 1 then
    be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
end
-- Flag 157: the three e_mecha4 bosses are beaten, door 8 behind them stays open.
if be:FLGisOn(157) == 1 then
    be:sd("MODELCTRL", "g_d3door", 8, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
end
-- The Gate Disk pad works from the start; the global g_security records that it is on.
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
g_security = 1
be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- Door 7 to the boss always starts open, so that the players can walk in; matg19.lua shuts it behind them when the
-- fight begins.
be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
-- The picture starts dark.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 293: a recorder has already shown the map of this floor. The map comes back, with a marker for each player.
if be:FLGisOn(293) == 1 then
    if be:MDLisLive("j_map308b3", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map308b3", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
