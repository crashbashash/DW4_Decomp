-- start.lua
-- Runs once the stage's files are loaded, before the stage begins: sets light, players, bushes, buttons, doors,
-- damage floors, healing place, return gate and boxes. Flags kept from an earlier visit decide which doors are
-- already open, which buttons are pressed and which walls are gone. If the recorder has shown the map (flag 293), the
-- map is put up as well.
local local_0
funcStartLayerSet()
-- Light colours are set only if the light setting of the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.8,0.8,1.0>/V<0.8,0.8,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.18,0.26,0.08>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- Entrance 1: the players start hidden, at any other they stand waiting. first.lua then brings them in, by the
-- stage-in helper or by walking.
if be:PLAYERgetPos() == 1 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The bushes. Entering the areas of enemy groups 7 and 8 plays SQ_FIRE on one of them.
be:sd("MODELCTRL", "g_dbush01", 0, "GENERATE", "V<320,10,5>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush01", 1, "GENERATE", "V<360,10,75>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush01", 2, "GENERATE", "V<200,10,165>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush01", 3, "GENERATE", "V<240,10,275>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush01", 4, "GENERATE", "V<655,10,20>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbush01", 5, "GENERATE", "V<585,10,60>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbush01", 6, "GENERATE", "V<695,10,180>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbush01", 7, "GENERATE", "V<625,10,220>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbush02", 0, "GENERATE", "V<620,10,20>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbush02", 1, "GENERATE", "V<620,10,60>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbush02", 2, "GENERATE", "V<660,10,180>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbush02", 3, "GENERATE", "V<660,10,220>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbush02", 4, "GENERATE", "V<320,10,40>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 5, "GENERATE", "V<360,10,40>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush02", 6, "GENERATE", "V<200,10,200>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 7, "GENERATE", "V<200,10,240>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush02", 8, "GENERATE", "V<240,10,200>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush02", 9, "GENERATE", "V<240,10,240>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush03", 0, "GENERATE", "V<240,10,165>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush03", 1, "GENERATE", "V<200,10,275>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush03", 2, "GENERATE", "V<360,10,5>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbush03", 3, "GENERATE", "V<320,10,75>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbush03", 4, "GENERATE", "V<585,10,20>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbush03", 5, "GENERATE", "V<655,10,60>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbush03", 6, "GENERATE", "V<625,10,180>/V<0,90,0>")
be:sd("MODELCTRL", "g_dbush03", 7, "GENERATE", "V<695,10,220>/V<0,-90,0>")
-- Button 0 opens door 4, button 1 opens door 6 and starts enemy group 10, button 2 starts enemy group 11.
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<25,35,35>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-260,10,20>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-260,10,140>/V<0,0,0>")
-- The ten doors, 0 to 9. The invisible wall in each is numbered one higher: door 0 has doorwall01.
be:sd("MODELCTRL", "g_d1door", 0, "GENERATE", "V<540,35,-260>/V<0,0,0>")
be:sd("MODELCTRL", "g_d1door", 1, "GENERATE", "V<440,35,-160>/V<0,90,0>")
be:sd("MODELCTRL", "g_d1door", 2, "GENERATE", "V<340,10,258>/V<0,0,0>")
be:sd("MODELCTRL", "g_d1door", 3, "GENERATE", "V<522,10,360>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d1door", 4, "GENERATE", "V<-40,35,40>/V<0,90,0>")
be:sd("MODELCTRL", "g_d1door", 5, "GENERATE", "V<-40,35,120>/V<0,90,0>")
be:sd("MODELCTRL", "g_d1door", 6, "GENERATE", "V<-300,10,-18>/V<0,0,0>")
be:sd("MODELCTRL", "g_d1door", 7, "GENERATE", "V<-358,10,120>/V<0,90,0>")
be:sd("MODELCTRL", "g_d1door", 8, "GENERATE", "V<-560,10,120>/V<0,90,0>")
be:sd("MODELCTRL", "g_d1door", 9, "GENERATE", "V<-760,10,120>/V<0,90,0>")
-- Damage floors: 0 to 2 are switched by the area script matt01.lua, 3 and 4 by matt02.lua, while a player is there.
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<340,10,0>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<340,10,40>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<340,10,80>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<-260,10,70>/V<0,-90,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<-260,10,90>/V<0,-90,0>")
-- The pad for the Gate Disk. It works only after enemy group 2 is beaten.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<540,35,-160>/V<0,0,0>")
-- The healing place for HP and its effect; behind it the return gate.
be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-500,10,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-500,10,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-850,10,120>/V<0,0,0>")
-- Flag 170: breakable wall 0 is destroyed. Until then flat lids (g_dcap 0 to 7) hide the room behind it.
if be:FLGisOn(170) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<740,0,0>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<740,0,-40>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<700,0,-80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<740,0,-80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<780,0,-80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<700,0,-120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<740,0,-120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<780,0,-120>/V<0,0,0>")
end
-- Flag 171: breakable wall 1 is destroyed. Until then the lids 8 to 10 hide what is behind it.
if be:FLGisOn(171) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<740,0,80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 9, "GENERATE", "V<740,0,120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 10, "GENERATE", "V<740,0,160>/V<0,0,0>")
end
-- The dungeon's recorders: whoever talks to one is shown the map of this floor.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<-300,10,-115>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<425,10,-355>/V<0,90,0>")
-- Box groups 1 to 16: flags 151 to 166 mean that the group of that number was already opened, so it is left out.
for i = 1, 16 do
    if be:FLGisOn(i + 150) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", i))
    end
end
-- The two breakable walls themselves, each only while it has not been destroyed.
if be:FLGisOn(170) ~= 1 then
    be:sd("MODELCTRL", "g_d1bkwall", 0, "GENERATE", "V<740,10,25>/V<0,0,0>")
end
if be:FLGisOn(171) ~= 1 then
    be:sd("MODELCTRL", "g_d1bkwall", 1, "GENERATE", "V<740,10,55>/V<0.0,180,0>")
end
-- The sign on each closed door: SQ_CLEAR beat the enemies, SQ_BUTTON find the button, SQ_BOSS the boss is behind it.
be:sd("MODELCTRL", "g_d1door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d1door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d1door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d1door", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d1door", 4, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d1door", 5, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d1door", 6, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d1door", 7, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d1door", 8, "SQ_BOSS")
be:sd("MODELCTRL", "g_d1door", 9, "SQ_CLEAR")
-- Flag 140: enemy group 2 is beaten. Doors 0 and 1 are open from the start and the Gate Disk pad has power.
if be:FLGisOn(140) == 1 then
    be:sd("MODELCTRL", "g_d1door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d1door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
    -- Tells the pad's area script (matc01.lua) that the pad is powered up.
    g_security = 1
end
-- Flag 141: enemy group 3 is beaten, door 2 stays open.
if be:FLGisOn(141) == 1 then
    be:sd("MODELCTRL", "g_d1door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Flag 144: enemy group 6 is beaten, door 3 stays open.
if be:FLGisOn(144) == 1 then
    be:sd("MODELCTRL", "g_d1door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 147: enemy group 9 is beaten, door 5 stays open.
if be:FLGisOn(147) == 1 then
    be:sd("MODELCTRL", "g_d1door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Flag 148: enemy group 10 is beaten. If not, button 1 can be pressed again and flag 168 (button 1 pressed) is
-- cleared.
if be:FLGisOn(148) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
    be:FLGset(168, 0)
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d1door", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
end
-- Flag 149: enemy group 11 is beaten, door 7 stays open. If not, button 2 and its flag 169 (pressed) are set back.
if be:FLGisOn(149) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
    be:FLGset(169, 0)
else
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d1door", 7, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Flag 150: the boss Mammos is beaten, door 9 stays open.
if be:FLGisOn(150) == 1 then
    be:sd("MODELCTRL", "g_d1door", 9, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
end
-- Flag 167: button 0 was pressed, door 4 stays open.
if be:FLGisOn(167) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d1door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
-- Both buttons 1 and 2 were pressed: damage floors 3 and 4 stay off for good.
if be:FLGisOn(168) == 1 and be:FLGisOn(169) == 1 then
    g_dmgfloor45 = 1
end
be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- Door 8 to the boss is always open at first; the boss scene shuts it behind the players.
be:sd("MODELCTRL", "g_d1door", 8, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
-- The screen starts black; first.lua fades the picture in.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 293: the map of this floor was shown by a recorder. Puts up the map and a marker for each player.
if be:FLGisOn(293) == 1 then
    if be:MDLisLive("j_map102b3", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map102b3", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
