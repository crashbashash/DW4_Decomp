-- start.lua
-- Runs when the stage's files are loaded, before first.lua: places the players, doors, floor buttons, breakable walls
-- and box groups for the chosen difficulty and restores what the saved flags remember. If the party was last in
-- another dungeon or quest (counter 2 is not 907, this one's number), it first clears flags 100 to 299, so everything
-- begins anew.
local local_0
-- Not used again in this script.
mswk81091 = "TALKFONT01/font00/I<10>"
funcStartLayerSet()
-- Colours of the two stage lights, only when the light setting of the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,1.05>/V<1.0,1.1,1.05>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.25,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- 907 is the number of this quest dungeon in counter 2, which remembers whose flags 100 to 299 are.
local local_1 = 907
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for ramNo = 100, 299 do
        be:FLGset(ramNo, 0)
    end
    -- Tells first.lua that the quest begins anew: it then sets the quest's count (counter 3) to 0.
    g_intro = 1
end
-- Normal difficulty. The branches for hard and very hard below repeat these steps; only the box groups and the
-- condition for door 7 differ.
if be:SYSgetDifficulty() == 0 then
    -- The last word is the sign on the closed door: SQ_BOSS the boss is behind it, SQ_CLEAR beat the enemies,
    -- SQ_BUTTON find the button.
    be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<-160,40,100>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<-40,40,100>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<-360,40,20>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<80,40,-20>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<-20,40,-600>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<140,40,-520>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<200,40,-460>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<300,40,-520>/V<0,0,0>/SQ_CLEAR")
    -- The four floor buttons that open door 4 when all of them are on.
    be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<-20,40,-485>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<-50,40,-520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 2, "GENERATE", "V<10,40,-520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 3, "GENERATE", "V<-20,40,-555>/V<0,0,0>")
    -- Flag 163: breakable wall 0 is destroyed. While it stands, the g_dcap objects 0 to 7, flat lids, hide the room
    -- behind it.
    if be:FLGisOn(163) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-20,30,-60>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<-20,30,-100>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-60,30,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-20,30,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<20,30,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<-60,30,-180>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<-20,30,-180>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<20,30,-180>/V<0,0,0>")
    end
    -- Flag 164: breakable wall 1 is destroyed. It is asked twice; flag 165 (wall 2 destroyed) was probably meant, as
    -- both walls belong to lids 8 to 10.
    if be:FLGisOn(164) + be:FLGisOn(164) < 1 then
        be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<180,30,-620>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 9, "GENERATE", "V<210,31,-620>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 10, "GENERATE", "V<240,30,-620>/V<0,0,0>")
    end
    -- Box groups 1 to 32, each unless its flag (114 to 145) says that it is finished. E is the normal difficulty, H
    -- hard, V very hard.
    for ramNo = 1, 32 do
        if be:FLGisOn(ramNo + 113) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-E%02d", ramNo))
        end
    end
    -- Flag 162: the g_dcellwall wall, which only a hit of the fire element destroys, is gone.
    if be:FLGisOn(162) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<240,40,260>/V<0,90,0>")
    end
    -- The three breakable walls, each unless its flag (163, 164, 165) says that it is destroyed. SQ_CUTLEFT and
    -- SQ_CUTRIGHT leave out one end.
    if be:FLGisOn(163) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 0, "GENERATE", "V<-20,40,-35>/V<0,0,0>")
    end
    if be:FLGisOn(164) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 1, "GENERATE", "V<155,40,-620>/V<0,-90,0>/SQ_CUTLEFT")
    end
    if be:FLGisOn(165) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 2, "GENERATE", "V<265,40,-620>/V<0,90,0>/SQ_CUTRIGHT")
    end
    -- Flag 104: enemy group 5 is finished. Door 3 is open from the start, and one can pass its invisible wall.
    if be:FLGisOn(104) == 1 then
        be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    end
    -- Flag 107: enemy group 8 is finished, so doors 5 and 6 are open.
    if be:FLGisOn(107) == 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    end
    -- Flag 108: enemy group 9 is finished, so door 7 is open.
    if be:FLGisOn(108) == 1 then
        be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
    end
    -- Doors 0, 1 and 2 work the other way round: open until all players stand in an area that shuts them, which sets
    -- flag 158, 159 or 160.
    if be:FLGisOn(158) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(159) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(160) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    -- Flag 161: all four buttons have been pressed. Door 4 is open and the buttons stay on; otherwise they wait to be
    -- hit.
    if be:FLGisOn(161) == 1 then
        be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
        for ramNo = 0, 3 do
            be:sd("MODELCTRL", "g_dbutton2", ramNo, "SQ_ONLOOP")
        end
    else
        for ramNo = 0, 3 do
            be:sd("MODELCTRL", "g_dbutton2", ramNo, "SQ_POWERON")
        end
    end
-- Hard difficulty: the same as normal, but with the box groups GBOX-H.
elseif be:SYSgetDifficulty() == 1 then
    be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<-160,40,100>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<-40,40,100>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<-360,40,20>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<80,40,-20>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<-20,40,-600>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<140,40,-520>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<200,40,-460>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<300,40,-520>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<-20,40,-485>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<-50,40,-520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 2, "GENERATE", "V<10,40,-520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 3, "GENERATE", "V<-20,40,-555>/V<0,0,0>")
    if be:FLGisOn(163) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-20,30,-60>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<-20,30,-100>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-60,30,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-20,30,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<20,30,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<-60,30,-180>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<-20,30,-180>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<20,30,-180>/V<0,0,0>")
    end
    if be:FLGisOn(164) + be:FLGisOn(164) < 1 then
        be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<180,30,-620>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 9, "GENERATE", "V<210,31,-620>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 10, "GENERATE", "V<240,30,-620>/V<0,0,0>")
    end
    for ramNo = 1, 32 do
        if be:FLGisOn(ramNo + 113) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-H%02d", ramNo))
        end
    end
    if be:FLGisOn(162) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<240,40,260>/V<0,90,0>")
    end
    if be:FLGisOn(163) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 0, "GENERATE", "V<-20,40,-35>/V<0,0,0>")
    end
    if be:FLGisOn(164) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 1, "GENERATE", "V<155,40,-620>/V<0,-90,0>/SQ_CUTLEFT")
    end
    if be:FLGisOn(165) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 2, "GENERATE", "V<265,40,-620>/V<0,90,0>/SQ_CUTRIGHT")
    end
    if be:FLGisOn(104) == 1 then
        be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    end
    if be:FLGisOn(107) == 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    end
    if be:FLGisOn(108) == 1 then
        be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
    end
    if be:FLGisOn(158) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(159) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(160) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    if be:FLGisOn(161) == 1 then
        be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
        for ramNo = 0, 3 do
            be:sd("MODELCTRL", "g_dbutton2", ramNo, "SQ_ONLOOP")
        end
    else
        for ramNo = 0, 3 do
            be:sd("MODELCTRL", "g_dbutton2", ramNo, "SQ_POWERON")
        end
    end
-- Very hard difficulty: the same layout, with 44 box groups instead of 32 and another condition for door 7.
elseif be:SYSgetDifficulty() == 2 then
    be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<-160,40,100>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<-40,40,100>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<-360,40,20>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<80,40,-20>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<-20,40,-600>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<140,40,-520>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<200,40,-460>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<300,40,-520>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<-20,40,-485>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<-50,40,-520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 2, "GENERATE", "V<10,40,-520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 3, "GENERATE", "V<-20,40,-555>/V<0,0,0>")
    if be:FLGisOn(163) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-20,30,-60>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<-20,30,-100>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-60,30,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-20,30,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<20,30,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<-60,30,-180>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<-20,30,-180>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<20,30,-180>/V<0,0,0>")
    end
    if be:FLGisOn(164) + be:FLGisOn(164) < 1 then
        be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<180,30,-620>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 9, "GENERATE", "V<210,31,-620>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 10, "GENERATE", "V<240,30,-620>/V<0,0,0>")
    end
    -- Box groups 1 to 44, with the flags 114 to 157.
    for ramNo = 1, 44 do
        if be:FLGisOn(ramNo + 113) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-V%02d", ramNo))
        end
    end
    if be:FLGisOn(162) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<240,40,260>/V<0,90,0>")
    end
    if be:FLGisOn(163) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 0, "GENERATE", "V<-20,40,-35>/V<0,0,0>")
    end
    if be:FLGisOn(164) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 1, "GENERATE", "V<155,40,-620>/V<0,-90,0>/SQ_CUTLEFT")
    end
    if be:FLGisOn(165) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 2, "GENERATE", "V<265,40,-620>/V<0,90,0>/SQ_CUTRIGHT")
    end
    if be:FLGisOn(104) == 1 then
        be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    end
    if be:FLGisOn(107) == 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    end
    -- Here door 7 is open only when enemy groups 12 (flag 111) and 13 (flag 112) are both finished; group 9 is not
    -- used on this difficulty.
    if be:FLGisOn(111) + be:FLGisOn(112) == 2 then
        be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
    end
    if be:FLGisOn(158) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(159) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(160) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    if be:FLGisOn(161) == 1 then
        be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
        for ramNo = 0, 3 do
            be:sd("MODELCTRL", "g_dbutton2", ramNo, "SQ_ONLOOP")
        end
    else
        for ramNo = 0, 3 do
            be:sd("MODELCTRL", "g_dbutton2", ramNo, "SQ_POWERON")
        end
    end
else
    -- Developers' warning that the difficulty is an unexpected one; shows nothing in the finished game.
    be:MsgBox("エラー：難易度が想定外です。")
end
-- Keeps the picture dark; first.lua then begins the stage.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
