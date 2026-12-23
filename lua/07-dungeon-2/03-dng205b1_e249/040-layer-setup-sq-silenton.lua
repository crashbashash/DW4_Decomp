-- start.lua
-- Sets up the stage before it begins: places players, doors, buttons, boxes, stones, towers and the recorder, and
-- restores what the flags say is already done, such as open doors and destroyed towers. Clears flags 100 to 299 first
-- if counter 2 is not yet 205, that is, if they still belong to another dungeon or quest.
local local_0
funcStartLayerSet()
-- A light setting of the options: if it is not 0, the stage gets other light colours. What the setting is called is
-- not known.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.1,1.1,0.9>/V<1.1,1.1,0.9>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.23,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- The players only wait here; the script first.lua brings them in.
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- 205 is this dungeon's number. Counter 2 remembers which dungeon or quest flags 100 to 299 belong to.
local local_1 = 205
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
end
-- Six pots. The Minotarumon's script aim_e_minotaru.lua uses these same places as points to walk to.
be:sd("MODELCTRL", "g_dpot", 0, "GENERATE", "V<-45,40,75>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 1, "GENERATE", "V<45,40,75>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 2, "GENERATE", "V<195,40,115>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 3, "GENERATE", "V<285,40,115>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 4, "GENERATE", "V<-285,40,-285>/V<0,0,0>")
be:sd("MODELCTRL", "g_dpot", 5, "GENERATE", "V<-195,40,-285>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 0, "GENERATE", "V<-40,40,355>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 1, "GENERATE", "V<-20,40,355>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 2, "GENERATE", "V<20,40,355>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 3, "GENERATE", "V<40,40,355>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 4, "GENERATE", "V<-120,40,-45>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 5, "GENERATE", "V<120,40,-45>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 6, "GENERATE", "V<0,40,-245>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 7, "GENERATE", "V<-40,40,-405>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 8, "GENERATE", "V<-20,40,-405>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 9, "GENERATE", "V<20,40,-405>/V<0,0,0>")
be:sd("MODELCTRL", "g_dcoffin", 10, "GENERATE", "V<40,40,-405>/V<0,0,0>")
-- Button 2 opens doors 2 and 3, button 3 opens door 8. Buttons 0 and 1 follow further down, as their kind depends on
-- the number of players.
be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<0,40,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<40,40,-360>/V<0,0,0>")
-- The healing place: whoever steps on it gets HP and MP filled (matc01.lua).
be:sd("MODELCTRL", "g_dallhealeffect", 0, "GENERATE", "V<0,40,-100>/V<0,0,0>")
be:sd("MODELCTRL", "g_dallhealbase", 0, "GENERATE", "V<0,40,-100>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 0, "GENERATE", "V<-60,40,120>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 1, "GENERATE", "V<60,40,120>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 2, "GENERATE", "V<-15,40,0>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 3, "GENERATE", "V<15,40,0>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 4, "GENERATE", "V<-240,40,60>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 5, "GENERATE", "V<-240,40,-100>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 6, "GENERATE", "V<240,40,60>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2door", 7, "GENERATE", "V<340,40,0>/V<0,90,0>")
be:sd("MODELCTRL", "g_d2door", 8, "GENERATE", "V<60,40,-360>/V<0,90,0>")
-- g_d2base and g_dbasewall stand in pairs at the same six places, each close to one of the pots. What they look like
-- is not known.
be:sd("MODELCTRL", "g_d2base", 0, "GENERATE", "V<-40,40,80>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2base", 1, "GENERATE", "V<40,40,80>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d2base", 2, "GENERATE", "V<200,40,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2base", 3, "GENERATE", "V<280,40,120>/V<0,-90,0>")
be:sd("MODELCTRL", "g_d2base", 4, "GENERATE", "V<-280,40,-280>/V<0,0,0>")
be:sd("MODELCTRL", "g_d2base", 5, "GENERATE", "V<-200,40,-280>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbasewall", 0, "GENERATE", "V<-40,40,80>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbasewall", 1, "GENERATE", "V<40,40,80>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbasewall", 2, "GENERATE", "V<200,40,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbasewall", 3, "GENERATE", "V<280,40,120>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dbasewall", 4, "GENERATE", "V<-280,40,-280>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbasewall", 5, "GENERATE", "V<-200,40,-280>/V<0,-90,0>")
-- The recorder: talking to it shows the map of this block and sets flag 291.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<0,40,-225>/V<0,0,0>")
-- Flag 106: enemy group 7 is beaten. Until then flag 121 is cleared, so that box group 7, whose end brings those
-- enemies, is put out again.
if be:FLGisOn(106) ~= 1 then
    be:FLGset(121, 0)
end
-- Flags 115 to 124 mean that box groups 1 to 10 are finished; only the others are put out.
for flagNo = 1, 10 do
    if be:FLGisOn(flagNo + 114) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", flagNo))
    end
end
-- Flags 129 and 130: stone 0 and stone 1 have been destroyed. No other script of this stage asks for them.
if be:FLGisOn(129) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 0, "GENERATE", "V<0,40,270>/V<0,0,0>")
end
if be:FLGisOn(130) ~= 1 then
    be:sd("MODELCTRL", "g_d2bkstone", 1, "GENERATE", "V<-300,40,0>/V<0,0,0>")
end
-- Flags 131 and 132: tower 0 and tower 1 have been destroyed. While a tower stands, the enemy groups that belong to
-- it begin anew each time they are finished.
if be:FLGisOn(131) ~= 1 then
    be:sd("MODELCTRL", "g_d2dktower", 0, "GENERATE", "V<-380,40,0>/V<0,0,0>")
end
if be:FLGisOn(132) ~= 1 then
    be:sd("MODELCTRL", "g_d2dktower", 1, "GENERATE", "V<380,40,0>/V<0,0,0>")
end
-- The sign on each closed door: SQ_CLEAR means beat the enemies, SQ_BUTTON means find the button.
be:sd("MODELCTRL", "g_d2door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 2, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 3, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 4, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 5, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 6, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d2door", 7, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d2door", 8, "SQ_BUTTON")
-- A single player gets two buttons of the kind g_dbutton1, which stay on once hit, so he can hit them one after the
-- other. Flags 125 and 126: button 0 and button 1 are on.
if be:SYSgetPlayerNinzu() == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<275,40,-35>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<275,40,35>/V<0,0,0>")
    if be:FLGisOn(125) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    end
    if be:FLGisOn(126) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    end
-- Several players get g_dbutton2, which goes off again: both must be on at the same moment. Unless that was done,
-- both flags are cleared and the buttons start anew.
else
    be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<275,40,-35>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<275,40,35>/V<0,0,0>")
    if be:FLGisOn(125) + be:FLGisOn(126) == 2 then
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
    else
        be:FLGset(125, 0)
        be:FLGset(126, 0)
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON")
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_POWERON")
    end
end
-- Both buttons were done: door 7 is open already, and its invisible wall lets the players through.
if be:FLGisOn(125) + be:FLGisOn(126) == 2 then
    be:sd("MODELCTRL", "g_d2door", 7, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Flag 127: button 2 has been hit, so doors 2 and 3 are open.
if be:FLGisOn(127) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d2door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d2door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 128: button 3 has been hit, so door 8 is open.
if be:FLGisOn(128) ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d2door", 8, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
end
-- Flag 101: enemy group 2 is beaten, so doors 0 and 1 are open.
if be:FLGisOn(101) == 1 then
    be:sd("MODELCTRL", "g_d2door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d2door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
end
-- Enemy groups 5, 10, 11 and 12, those of tower 0, are all beaten for good: doors 4 and 5 are open.
if be:FLGisOn(104) + be:FLGisOn(109) + be:FLGisOn(110) + be:FLGisOn(111) == 4 then
    be:sd("MODELCTRL", "g_d2door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d2door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
end
-- Enemy groups 8, 13, 14 and 15, those of tower 1, are all beaten for good: door 6 is open.
if be:FLGisOn(107) + be:FLGisOn(112) + be:FLGisOn(113) + be:FLGisOn(114) == 4 then
    be:sd("MODELCTRL", "g_d2door", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
end
-- The screen is dark at once.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 291: the recorder has shown the map of this block. The map and a cursor for each player are put on the screen
-- again. These are scene steps, and no DMrun starts them here.
if be:FLGisOn(291) == 1 then
    if be:MDLisLive("j_map205b1", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map205b1", 0, "GENERATE", "SQ_OPEN")
    end
    local local_2
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
