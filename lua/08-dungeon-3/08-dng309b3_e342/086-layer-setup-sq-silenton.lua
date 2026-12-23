-- start.lua
-- Sets up the stage once its files are loaded: light, players, security gate, MP healing place, damage floors,
-- buttons, doors, recorders and boxes. The saved flags of this dungeon decide which doors are already open, which
-- boxes and which breakable wall still stand, and whether the map is shown.
local local_0
funcStartLayerSet()
-- Light colours, set only when the light setting of the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,1.05>/V<1.0,1.1,1.05>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.25,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- Entrance 2 is the arrival by the 'trans' entrance: the players stay hidden until first.lua brings them in.
-- Otherwise they stand waiting for their walk in.
if be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The pad for the Gate Disk; it does not work before enemy group 9 is beaten (flag 165).
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<40,65,340>/V<0,0,0>")
-- The healing place for MP and its glow.
be:sd("MODELCTRL", "g_dmpheal", 0, "GENERATE", "V<270,40,-500>/V<0,90,0>")
be:sd("MODELCTRL", "g_dmphealeffect", 0, "GENERATE", "V<270,40,-500>/V<0,0,0>")
-- Damage floors; matt01.lua switches 0 and 1 on while a player is near, matt02.lua 2 and 3.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-440,40,-140>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<-320,40,-80>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<320,40,-60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<260,40,-220>/V<0,0,0>")
-- Buttons to hit: 0 and 1 together open door 0, 2 opens doors 5 and 6, 3 opens door 9.
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<80,40,700>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<160,40,700>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-160,40,-20>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<205,40,-380>/V<0,0,0>")
-- The eleven doors, 0 to 10. The invisible wall in door n is doorwall n+1.
be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<180,40,660>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<40,65,240>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<140,65,340>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<300,40,100>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<-380,40,20>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<-180,40,-20>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<-160,40,-35>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<-280,40,-360>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 8, "GENERATE", "V<-40,65,-280>/V<0,0,0>")
be:sd("MODELCTRL", "g_d3door", 9, "GENERATE", "V<225,40,-380>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d3door", 10, "GENERATE", "V<-80,40,-640>/V<0,0,0>")
-- Three recorders; talking to one shows the map of this block and sets flag 293.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<-160,40,-340>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<120,40,60>/V<0,90,0>")
be:sd("MODELCTRL", "n_recorderdng", 2, "GENERATE", "V<-120,40,180>/V<0,-90,0>")
-- Box groups 1 to 23: flags 183 to 205 are set when a group is finished, and then it is not put there again.
for i = 1, 23 do
    if be:FLGisOn(i + 182) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", i))
    end
end
-- The breakable cell wall, unless it was destroyed before (flag 210, set by ded_g_dcellwall.lua).
if be:FLGisOn(210) ~= 1 then
    be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<120,40,-275>/V<0,0,0>")
end
-- The sign on each closed door: SQ_BUTTON means find the button, SQ_CLEAR means beat the enemies.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d3door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 5, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d3door", 6, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d3door", 7, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 8, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d3door", 9, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d3door", 10, "SQ_CLEAR")
-- Flags 206 to 209: button 0 to 3 was hit. A button not yet hit is made ready, one already hit is shown as on.
if be:FLGisOn(206) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
end
if be:FLGisOn(207) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
end
-- Door 0 needs both buttons, 0 and 1.
if be:FLGisOn(206) + be:FLGisOn(207) == 2 then
    be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
if be:FLGisOn(208) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
end
if be:FLGisOn(209) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d3door", 9, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
end
-- From here: doors opened by beating a group are open at once. Flag 164: enemy group 8 is beaten, door 4.
if be:FLGisOn(164) == 1 then
    be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Flag 165: enemy group 9 is beaten. Doors 1 and 2 are open and the security gate has power.
if be:FLGisOn(165) == 1 then
    be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
    -- Remembers for this visit that the security gate is on.
    g_security = 1
end
-- Flag 169: enemy group 13 is beaten, door 3.
if be:FLGisOn(169) == 1 then
    be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 177: enemy group 21 is beaten, door 8.
if be:FLGisOn(177) == 1 then
    be:sd("MODELCTRL", "g_d3door", 8, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
end
-- Flag 181: enemy group 25 is beaten, door 7.
if be:FLGisOn(181) == 1 then
    be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Flag 182: enemy group 26 is beaten, door 10.
if be:FLGisOn(182) == 1 then
    be:sd("MODELCTRL", "g_d3door", 10, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
end
be:sd("MODELCTRL", "g_dmphealeffect", 0, "SQ_POWERON")
-- Covers the screen in black at once.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 293: a recorder has already shown the map. Brings it up again, with a cursor for each player.
if be:FLGisOn(293) == 1 then
    if be:MDLisLive("j_map309b3", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map309b3", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
