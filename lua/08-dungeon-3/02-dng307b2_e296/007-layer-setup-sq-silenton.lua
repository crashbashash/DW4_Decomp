-- start.lua
-- Sets up the stage when its files are loaded: light, players, doors, buttons, pads, box groups and breakable walls.
-- The stage's flags bring back what was done on an earlier visit: beaten enemy groups and pressed buttons leave their
-- doors open, emptied boxes and broken walls stay away, and the map is shown again (flag 292).
local local_0
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,1.05>/V<1.0,1.1,1.05>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.25,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- Entrance 1 has a special arrival, played by first.lua, so the players are hidden until then.
if be:PLAYERgetPos() == 1 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- Pad for the Gate Disk, then the healing place for HP and the damage floor.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<-120,10,-335>/V<0,0,0>")
be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-40,10,300>/V<0,0,0>")
be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-40,10,300>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-360,10,-60>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<0,10,140>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<120,10,180>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<-120,10,-280>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<240,10,-200>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<240,10,-80>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<180,10,-20>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<140,10,180>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<-40,10,200>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<-100,10,300>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<-300,10,300>/V<0,90,0>")
be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-390,10,300>/V<0,0,0>")
-- g_dcap objects are flat lids that hide what is behind a breakable wall. Lid 0 is left out once wall 0 is broken
-- (136) or enemy group 3 is beaten (116).
if be:FLGisOn(136) + be:FLGisOn(116) == 0 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<240,0,-220>/V<0,0,0>")
end
-- The same for lid 1: wall 1 broken (137) or enemy group 5 beaten (118).
if be:FLGisOn(137) + be:FLGisOn(118) == 0 then
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<240,0,-100>/V<0,0,0>")
end
-- Six lids cover the larger space behind wall 2, until that wall is broken (138).
if be:FLGisOn(138) == 0 then
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<80,0,100>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<120,0,100>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<80,0,140>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<120,0,140>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<80,0,180>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<120,0,180>/V<0,0,0>")
end
-- The dungeon's recorder: talking to it shows the map and sets flag 292.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<240,10,60>/V<0,0,0>")
-- Flags 125 to 133 stand for box groups 1 to 9: a finished group is not put out again.
for i = 1, 9 do
    if be:FLGisOn(i + 124) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", i))
    end
end
-- The three breakable walls, each only while its flag (136 to 138) says that it is not broken.
if be:FLGisOn(136) ~= 1 then
    be:sd("MODELCTRL", "g_d3bkwall", 0, "GENERATE", "V<240,10,-245>/V<0,180,0>")
end
if be:FLGisOn(137) ~= 1 then
    be:sd("MODELCTRL", "g_d3bkwall", 1, "GENERATE", "V<240,10,-125>/V<0,180,0>")
end
if be:FLGisOn(138) ~= 1 then
    be:sd("MODELCTRL", "g_d3bkwall", 2, "GENERATE", "V<55,10,140>/V<0,-90,0>")
    -- Leaves out both ends of this wall.
    be:sd("MODELCTRL", "g_d3bkwall", 2, "SQ_CUTBOTH")
end
-- The sign on a closed door: SQ_CLEAR beat the enemies, SQ_BUTTON find the button, SQ_BOSS the boss is behind it.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 4, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d3door", 5, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d3door", 6, "SQ_BOSS")
be:sd("MODELCTRL", "g_d3door", 7, "SQ_CLEAR")
-- Flag 134: button 0 was hit and has opened door 5. Otherwise the button is made ready.
if be:FLGisOn(134) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Flag 135: button 1 was hit and has opened door 4.
if be:FLGisOn(135) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Flag 114: enemy group 1 is beaten. Door 0 is open and the Gate Disk pad works; matc01.lua asks for g_security.
if be:FLGisOn(114) == 1 then
    be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
    g_security = 1
end
-- Flag 116: enemy group 3 is beaten, door 1 is open.
if be:FLGisOn(116) == 1 then
    be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
end
-- Flag 118: enemy group 5 is beaten, doors 2 and 3 are open.
if be:FLGisOn(118) == 1 then
    be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 124: the boss Tonogeko is beaten, door 7 is open.
if be:FLGisOn(124) == 1 then
    be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- The boss door 6 always starts open, so that the party can walk in; matg10.lua shuts it in the scene before the
-- fight.
be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
-- The picture begins dark.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- The recorder has shown the map before: map and one cursor for each player are put on the screen again.
if be:FLGisOn(292) == 1 then
    if be:MDLisLive("j_map307b2", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map307b2", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
