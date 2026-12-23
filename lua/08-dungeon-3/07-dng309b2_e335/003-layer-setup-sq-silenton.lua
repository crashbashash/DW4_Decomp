-- start.lua
-- Sets up the stage once its files are loaded: light, players, security gate, damage floor, doors, buttons,
-- recorders, boxes and cell wall. Flags saved on earlier visits decide which boxes and wall still appear, which doors
-- are already open, whether the pad for the Gate Disk works and whether the map is shown.
local local_0
funcStartLayerSet()
-- Colours of the stage's two lights, set only when the light mode in the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,1.05>/V<1.0,1.1,1.05>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.25,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- Entrance 2: the players are hidden at first; at any other they stand ready for the walk in. first.lua then brings
-- them in. Who uses entrance 2 is not shown here.
if be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The security gate, the pad for the Gate Disk. It stays off until enemy group 7 is finished (flag 133).
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<20,65,60>/V<0,0,0>")
-- The damage floor. matt01.lua switches it on while a player is in its area and off when nobody is left there.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-220,40,380>/V<0,0,0>")
-- Two buttons that players hit: button 0 opens door 2, button 1 opens door 3 (hit_g_dbutton1.lua).
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<260,40,-60>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<380,65,-260>/V<0,0,0>")
-- The six doors, 0 to 5. The invisible walls doorwall01 to doorwall06 block them in the same order.
be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<120,65,60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<20,65,-40>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<280,40,-100>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<380,65,-280>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<-480,40,-380>/V<0,90,0>")
be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<380,65,-480>/V<0,0,0>")
-- Two dungeon recorders. Whoever talks to one is shown the map of this block, and flag 292 is set.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<-180,40,-380>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<260,40,-100>/V<0,0,0>")
-- Box groups 1 to 9 belong to flags 145 to 153, each set when its group is finished; finished boxes do not come
-- again.
for i = 1, 9 do
    if be:FLGisOn(i + 144) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", i))
    end
end
-- Flag 156: the cell wall has been destroyed. It breaks only when hit by an attack of the element fire.
if be:FLGisOn(156) ~= 1 then
    be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<260,40,-40>/V<0,0,0>")
end
-- Signs on the closed doors: SQ_CLEAR means beat the enemies, SQ_BUTTON means find the button.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 2, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d3door", 3, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d3door", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 5, "SQ_CLEAR")
-- Flag 154: button 0 has been pressed. If not, the button is ready to be hit; if so, it is on and door 2 stands open.
if be:FLGisOn(154) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Flag 155: button 1 has been pressed. The same for door 3.
if be:FLGisOn(155) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 133: enemy group 7 is finished. Doors 0 and 1 are open and the security gate is on.
if be:FLGisOn(133) == 1 then
    be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
    -- Marks the gate as switched on for this visit; matc01.lua runs the pad only then.
    g_security = 1
end
-- Flag 141: enemy group 15 is finished, so door 4 is open.
if be:FLGisOn(141) == 1 then
    be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Flag 144: enemy group 18 is finished, so door 5 is open.
if be:FLGisOn(144) == 1 then
    be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- The model that covers the picture; it begins with the screen dark.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 292 (the map of a dungeon's floor 2 has been shown): the map and a marker for each player are added as steps
-- of a scene, unless they are already there. This script does not start the scene itself.
if be:FLGisOn(292) == 1 then
    if be:MDLisLive("j_map309b2", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map309b2", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
