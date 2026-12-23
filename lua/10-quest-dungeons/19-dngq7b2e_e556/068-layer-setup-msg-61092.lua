-- start.lua
-- Builds the stage once its files are loaded: places players, doors, buttons, breakable walls, healing place and
-- return gate, and starts the difficulty's box groups. The stage's flags decide which doors are open and which boxes
-- and walls are left out. The three difficulties differ only in their box groups.
local local_0
-- Message about the beaten boss. It is only prepared here, this script does not show it.
mswk61092 = "TALKFONT01/font00/I<10>"
funcStartLayerSet()
-- Colours of the stage's two lights, only when the light setting of the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,1.05>/V<1.0,1.1,1.05>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.25,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- Normal difficulty. The branches for hard and very hard below do the same with other box groups.
if be:SYSgetDifficulty() == 0 then
    -- The last word is the sign on the closed door: SQ_CLEAR beat the enemies, SQ_BUTTON find the button, SQ_BOSS the
    -- boss is behind it.
    be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<720,10,-300>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<440,10,-380>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<435,10,-220>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<120,10,-340>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<-40,10,-220>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<-140,10,-280>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<-160,10,-260>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<-420,35,-480>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 8, "GENERATE", "V<-520,35,-380>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 9, "GENERATE", "V<-420,35,-160>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 10, "GENERATE", "V<-520,35,-260>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 11, "GENERATE", "V<-720,10,-100>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 12, "GENERATE", "V<-660,10,160>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 13, "GENERATE", "V<-640,10,180>/V<0,90,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 14, "GENERATE", "V<-660,10,200>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 15, "GENERATE", "V<-680,10,180>/V<0,90,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 16, "GENERATE", "V<-700,10,400>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 17, "GENERATE", "V<-580,10,400>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 18, "GENERATE", "V<-440,10,540>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 19, "GENERATE", "V<-240,10,540>/V<0,90,0>/SQ_CLEAR")
    -- The four buttons that open doors 12 to 15 when they are hit (hit_g_dbutton1.lua).
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-660,10,145>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-625,10,180>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-660,10,215>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<-695,10,180>/V<0,0,0>")
    -- The healing place before the boss's door 18, and the return gate behind door 19.
    be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-500,10,540>/V<0,90,0>")
    be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-500,10,540>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-150,10,540>/V<0,0,0>")
    -- Flag 177: enemy group 12 is finished; 248: the wall g_d3bkwall is broken. Either one leaves out the g_dcap lids
    -- that hide the room behind the wall.
    if be:FLGisOn(177) ~= 1 and be:FLGisOn(248) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-700,0,-220>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<-700,0,-180>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-700,0,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-700,0,-100>/V<0,0,0>")
    end
    -- Box groups 1 to 28 have the flags 188 to 215, set when a group is finished: finished boxes do not come back.
    for ramNo = 1, 28 do
        if be:FLGisOn(ramNo + 187) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-E%02d", ramNo))
        end
    end
    -- Flag 247: the wall g_dcellwall, which breaks only by fire, is already destroyed.
    if be:FLGisOn(247) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<760,10,-300>/V<0,90,0>")
    end
    -- Flag 248: the breakable wall g_d3bkwall is already broken.
    if be:FLGisOn(248) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 0, "GENERATE", "V<-700,10,-245>/V<0,180,0>")
    end
    -- From here doors opened on an earlier visit are open at once. Flag 166: enemy group 1 is finished, 167: group 2.
    if be:FLGisOn(166) == 1 then
        be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(167) == 1 then
        be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    -- Door 4 needs two groups: flag 171 is enemy group 6 finished, 172 group 7.
    if be:FLGisOn(171) == 1 and be:FLGisOn(172) == 1 then
        be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
    -- Flag 174: enemy group 9 is finished, which opens doors 7 and 8.
    if be:FLGisOn(174) == 1 then
        be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d3door", 8, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
    end
    -- Flag 175: enemy group 10 is finished, which opens doors 9 and 10.
    if be:FLGisOn(175) == 1 then
        be:sd("MODELCTRL", "g_d3door", 9, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d3door", 10, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
    end
    -- Flag 177: enemy group 12 is finished, which opens door 11.
    if be:FLGisOn(177) == 1 then
        be:sd("MODELCTRL", "g_d3door", 11, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
    end
    -- Flag 185: enemy group 20 is finished (door 16); 186 below: group 21 (door 17).
    if be:FLGisOn(185) == 1 then
        be:sd("MODELCTRL", "g_d3door", 16, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall17", 0, "OFFHIT")
    end
    if be:FLGisOn(186) == 1 then
        be:sd("MODELCTRL", "g_d3door", 17, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall18", 0, "OFFHIT")
    end
    -- Flag 187: the boss Tonogeko is beaten, so door 19 to the return gate is open.
    if be:FLGisOn(187) == 1 then
        be:sd("MODELCTRL", "g_d3door", 19, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall20", 0, "OFFHIT")
    end
    -- Doors 2, 5 and 6 work the other way: open at first, they shut behind the players for good. Flags 244 to 246
    -- mean already shut (matg03, matt02, matt01).
    if be:FLGisOn(244) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    if be:FLGisOn(245) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    end
    if be:FLGisOn(246) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    end
    -- Flags 249 to 252: button 0 to 3 has been hit. Button 0 opens door 12 and, as here, also door 14.
    if be:FLGisOn(249) == 1 then
        be:sd("MODELCTRL", "g_d3door", 12, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
    end
    -- Door 13 is open by button 1 (flag 250) or button 2 (251).
    if be:FLGisOn(250) == 1 or be:FLGisOn(251) == 1 then
        be:sd("MODELCTRL", "g_d3door", 13, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
    end
    -- Door 14 is open by button 0 (flag 249) or button 3 (252).
    if be:FLGisOn(249) == 1 or be:FLGisOn(252) == 1 then
        be:sd("MODELCTRL", "g_d3door", 14, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT")
    end
    if be:FLGisOn(250) == 1 then
        be:sd("MODELCTRL", "g_d3door", 15, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT")
    end
    -- Buttons already hit stand as pressed, the others are ready to be hit.
    for ramNo = 0, 3 do
        if be:FLGisOn(249 + ramNo) == 1 then
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_SILENTON")
        else
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_POWERON")
        end
    end
    -- Doors 3 and 18 always start open: matg05.lua shuts 3 for the fight with enemy group 5, matg15.lua shuts 18 for
    -- the boss Tonogeko.
    be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 18, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall19", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- Hard: the same as normal, but with the GBOX-H box groups.
elseif be:SYSgetDifficulty() == 1 then
    be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<720,10,-300>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<440,10,-380>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<435,10,-220>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<120,10,-340>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<-40,10,-220>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<-140,10,-280>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<-160,10,-260>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<-420,35,-480>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 8, "GENERATE", "V<-520,35,-380>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 9, "GENERATE", "V<-420,35,-160>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 10, "GENERATE", "V<-520,35,-260>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 11, "GENERATE", "V<-720,10,-100>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 12, "GENERATE", "V<-660,10,160>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 13, "GENERATE", "V<-640,10,180>/V<0,90,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 14, "GENERATE", "V<-660,10,200>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 15, "GENERATE", "V<-680,10,180>/V<0,90,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 16, "GENERATE", "V<-700,10,400>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 17, "GENERATE", "V<-580,10,400>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 18, "GENERATE", "V<-440,10,540>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 19, "GENERATE", "V<-240,10,540>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-660,10,145>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-625,10,180>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-660,10,215>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<-695,10,180>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-500,10,540>/V<0,90,0>")
    be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-500,10,540>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-150,10,540>/V<0,0,0>")
    if be:FLGisOn(177) ~= 1 and be:FLGisOn(248) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-700,0,-220>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<-700,0,-180>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-700,0,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-700,0,-100>/V<0,0,0>")
    end
    for ramNo = 1, 28 do
        if be:FLGisOn(ramNo + 187) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-H%02d", ramNo))
        end
    end
    -- Only on hard and very hard: more box groups, here 33 to 40 (flags 220 to 227). Groups 29 to 32 are not started
    -- here.
    for ramNo = 33, 40 do
        if be:FLGisOn(ramNo + 187) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-H%02d", ramNo))
        end
    end
    if be:FLGisOn(247) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<760,10,-300>/V<0,90,0>")
    end
    if be:FLGisOn(248) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 0, "GENERATE", "V<-700,10,-245>/V<0,180,0>")
    end
    if be:FLGisOn(166) == 1 then
        be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(167) == 1 then
        be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(171) == 1 and be:FLGisOn(172) == 1 then
        be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
    if be:FLGisOn(174) == 1 then
        be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d3door", 8, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
    end
    if be:FLGisOn(175) == 1 then
        be:sd("MODELCTRL", "g_d3door", 9, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d3door", 10, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
    end
    if be:FLGisOn(177) == 1 then
        be:sd("MODELCTRL", "g_d3door", 11, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
    end
    if be:FLGisOn(185) == 1 then
        be:sd("MODELCTRL", "g_d3door", 16, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall17", 0, "OFFHIT")
    end
    if be:FLGisOn(186) == 1 then
        be:sd("MODELCTRL", "g_d3door", 17, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall18", 0, "OFFHIT")
    end
    if be:FLGisOn(187) == 1 then
        be:sd("MODELCTRL", "g_d3door", 19, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall20", 0, "OFFHIT")
    end
    if be:FLGisOn(244) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    if be:FLGisOn(245) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    end
    if be:FLGisOn(246) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    end
    if be:FLGisOn(249) == 1 then
        be:sd("MODELCTRL", "g_d3door", 12, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
    end
    if be:FLGisOn(250) == 1 or be:FLGisOn(251) == 1 then
        be:sd("MODELCTRL", "g_d3door", 13, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
    end
    if be:FLGisOn(249) == 1 or be:FLGisOn(252) == 1 then
        be:sd("MODELCTRL", "g_d3door", 14, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT")
    end
    if be:FLGisOn(250) == 1 then
        be:sd("MODELCTRL", "g_d3door", 15, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT")
    end
    for ramNo = 0, 3 do
        if be:FLGisOn(249 + ramNo) == 1 then
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_SILENTON")
        else
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_POWERON")
        end
    end
    be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 18, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall19", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- Very hard: the same again, with the GBOX-V box groups.
elseif be:SYSgetDifficulty() == 2 then
    be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<720,10,-300>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<440,10,-380>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<435,10,-220>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<120,10,-340>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<-40,10,-220>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<-140,10,-280>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<-160,10,-260>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<-420,35,-480>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 8, "GENERATE", "V<-520,35,-380>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 9, "GENERATE", "V<-420,35,-160>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 10, "GENERATE", "V<-520,35,-260>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 11, "GENERATE", "V<-720,10,-100>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 12, "GENERATE", "V<-660,10,160>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 13, "GENERATE", "V<-640,10,180>/V<0,90,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 14, "GENERATE", "V<-660,10,200>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 15, "GENERATE", "V<-680,10,180>/V<0,90,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 16, "GENERATE", "V<-700,10,400>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 17, "GENERATE", "V<-580,10,400>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 18, "GENERATE", "V<-440,10,540>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 19, "GENERATE", "V<-240,10,540>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-660,10,145>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-625,10,180>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-660,10,215>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<-695,10,180>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-500,10,540>/V<0,90,0>")
    be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-500,10,540>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-150,10,540>/V<0,0,0>")
    if be:FLGisOn(177) ~= 1 and be:FLGisOn(248) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-700,0,-220>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<-700,0,-180>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-700,0,-140>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-700,0,-100>/V<0,0,0>")
    end
    for ramNo = 1, 28 do
        if be:FLGisOn(ramNo + 187) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-V%02d", ramNo))
        end
    end
    -- Very hard has the most boxes: groups 33 to 56 too (flags 220 to 243).
    for ramNo = 33, 56 do
        if be:FLGisOn(ramNo + 187) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-V%02d", ramNo))
        end
    end
    if be:FLGisOn(247) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<760,10,-300>/V<0,90,0>")
    end
    if be:FLGisOn(248) ~= 1 then
        be:sd("MODELCTRL", "g_d3bkwall", 0, "GENERATE", "V<-700,10,-245>/V<0,180,0>")
    end
    if be:FLGisOn(166) == 1 then
        be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(167) == 1 then
        be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(171) == 1 and be:FLGisOn(172) == 1 then
        be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
    if be:FLGisOn(174) == 1 then
        be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d3door", 8, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
    end
    if be:FLGisOn(175) == 1 then
        be:sd("MODELCTRL", "g_d3door", 9, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d3door", 10, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
    end
    if be:FLGisOn(177) == 1 then
        be:sd("MODELCTRL", "g_d3door", 11, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
    end
    if be:FLGisOn(185) == 1 then
        be:sd("MODELCTRL", "g_d3door", 16, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall17", 0, "OFFHIT")
    end
    if be:FLGisOn(186) == 1 then
        be:sd("MODELCTRL", "g_d3door", 17, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall18", 0, "OFFHIT")
    end
    if be:FLGisOn(187) == 1 then
        be:sd("MODELCTRL", "g_d3door", 19, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall20", 0, "OFFHIT")
    end
    if be:FLGisOn(244) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    if be:FLGisOn(245) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    end
    if be:FLGisOn(246) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    end
    if be:FLGisOn(249) == 1 then
        be:sd("MODELCTRL", "g_d3door", 12, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
    end
    if be:FLGisOn(250) == 1 or be:FLGisOn(251) == 1 then
        be:sd("MODELCTRL", "g_d3door", 13, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
    end
    if be:FLGisOn(249) == 1 or be:FLGisOn(252) == 1 then
        be:sd("MODELCTRL", "g_d3door", 14, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT")
    end
    if be:FLGisOn(250) == 1 then
        be:sd("MODELCTRL", "g_d3door", 15, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT")
    end
    for ramNo = 0, 3 do
        if be:FLGisOn(249 + ramNo) == 1 then
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_SILENTON")
        else
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_POWERON")
        end
    end
    be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d3door", 18, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall19", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
else
    -- The developers' warning that the difficulty is not an expected one; nothing is shown in the finished game.
    be:MsgBox("エラー：難易度が想定外です。")
end
-- The picture starts dark; first.lua lightens it when the stage begins.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
