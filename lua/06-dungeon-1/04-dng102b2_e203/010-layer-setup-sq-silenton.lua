-- start.lua
-- Sets up the stage once its files are loaded: players, light, security gate, damage floors, buttons, doors,
-- recorders and boxes. Flags of the stage restore opened doors, pressed buttons and finished box groups; flag 292
-- (map of this floor shown) brings back the map.
local local_0
funcStartLayerSet()
-- The light mode is a setting of the options; any value but 0 gives the stage these light colours.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.8,0.8,1.0>/V<0.8,0.8,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.18,0.26,0.08>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- Entrance 2 is the 'trans' arrival: the players stay hidden until first.lua brings them in. At the others they stand
-- ready to walk in.
if be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The pad for the Gate Disk; it has no power until enemy group 3 is finished.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<-160,40,-80>/V<0,0,0>")
-- Three damage floors in a row; matt01.lua switches them on only while a player is in their area.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<220,40,-140>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<260,40,-140>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<300,40,-140>/V<0,0,0>")
-- Button 0 opens doors 1 and 2, button 1 door 4, button 2 door 6 (hit_g_dbutton1.lua).
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-40,40,-60>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<275,40,-535>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-160,40,460>/V<0,0,0>")
-- Three kinds of g_dbush objects, in four clusters. What sets the kinds apart is not known; matg09.lua and matg10.lua
-- play SQ_FIRE on one of them.
be:sd("MODELCTRL", "g_dbush03", 0, "GENERATE", "V<-60,40,145>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush03", 1, "GENERATE", "V<-100,40,175>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush03", 2, "GENERATE", "V<-320,40,105>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush03", 3, "GENERATE", "V<-400,40,175>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush03", 4, "GENERATE", "V<100,40,-175>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush03", 5, "GENERATE", "V<60,40,-105>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush03", 6, "GENERATE", "V<340,40,-375>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush03", 7, "GENERATE", "V<300,40,-185>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush02", 0, "GENERATE", "V<-400,40,140>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 1, "GENERATE", "V<-320,40,140>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 2, "GENERATE", "V<60,40,-140>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 3, "GENERATE", "V<100,40,-140>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 4, "GENERATE", "V<300,40,-340>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 5, "GENERATE", "V<300,40,-300>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 6, "GENERATE", "V<300,40,-260>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 7, "GENERATE", "V<300,40,-220>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 8, "GENERATE", "V<340,40,-340>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 9, "GENERATE", "V<340,40,-300>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 10, "GENERATE", "V<340,40,-260>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 11, "GENERATE", "V<340,40,-220>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush01", 0, "GENERATE", "V<-100,40,145>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush01", 1, "GENERATE", "V<-60,40,175>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush01", 2, "GENERATE", "V<-400,40,105>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush01", 3, "GENERATE", "V<-320,40,175>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush01", 4, "GENERATE", "V<60,40,-175>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush01", 5, "GENERATE", "V<100,40,-105>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush01", 6, "GENERATE", "V<300,40,-375>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush01", 7, "GENERATE", "V<340,40,-185>/V<0,180,0>")
-- Seven doors, 0 to 6. The invisible wall in each is doorwall01 to doorwall07, so its number is one higher than the
-- door's.
be:sd("MODELCTRL", "g_d1door", 0, "GENERATE", "V<-160,40,-160>/V<0,0,0>")
be:sd("MODELCTRL", "g_d1door", 1, "GENERATE", "V<-60,40,-60>/V<0,90,0>")
be:sd("MODELCTRL", "g_d1door", 2, "GENERATE", "V<-260,40,-60>/V<0,90,0>")
be:sd("MODELCTRL", "g_d1door", 3, "GENERATE", "V<80,40,-200>/V<0,0,0>")
be:sd("MODELCTRL", "g_d1door", 4, "GENERATE", "V<240,40,-560>/V<0,0,0>")
be:sd("MODELCTRL", "g_d1door", 5, "GENERATE", "V<-260,40,500>/V<0,90,0>")
be:sd("MODELCTRL", "g_d1door", 6, "GENERATE", "V<-160,40,560>/V<0,0,0>")
-- Two recorders; hitting one shows the map of this floor.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<240,40,-660>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<120,40,-60>/V<0,-90,0>")
-- Box groups 1 to 9: flags 127 to 135 are set when a group is finished, and it is then not put up again.
for i = 1, 9 do
    if be:FLGisOn(i + 126) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", i))
    end
end
-- The sign on each closed door: SQ_CLEAR beat the enemies (doors 0, 3, 5), SQ_BUTTON find the button (doors 1, 2, 4,
-- 6).
be:sd("MODELCTRL", "g_d1door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d1door", 1, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d1door", 2, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d1door", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d1door", 4, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d1door", 5, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d1door", 6, "SQ_BUTTON")
-- Flag 136: button 0 has been hit. If so, it is on already and doors 1 and 2 stand open; if not, it waits to be hit.
if be:FLGisOn(136) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d1door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d1door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Flag 137: button 1 has been hit, door 4 is open.
if be:FLGisOn(137) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d1door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Flag 138: button 2 has been hit, door 6 is open.
if be:FLGisOn(138) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d1door", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
end
-- Flag 117: enemy group 3 is finished. The security gate has power and door 0 is open.
if be:FLGisOn(117) == 1 then
    be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
    -- Tells the stage's other scripts during this visit that the security gate has power.
    g_security = 1
    be:sd("MODELCTRL", "g_d1door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flag 118: enemy group 4 is finished, door 3 is open.
if be:FLGisOn(118) == 1 then
    be:sd("MODELCTRL", "g_d1door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 126: enemy group 12 is finished, door 5 is open.
if be:FLGisOn(126) == 1 then
    be:sd("MODELCTRL", "g_d1door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Keeps the screen dark; first.lua makes it light.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 292: a recorder has already shown the map of this floor. The map and a cursor for each player come back unless
-- they are there.
if be:FLGisOn(292) == 1 then
    if be:MDLisLive("j_map102b2", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map102b2", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
