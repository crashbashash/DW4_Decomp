-- start.lua
-- Sets up the stage once its files are loaded: places players, doors, buttons, boxes, the healing place, the return
-- gate and the persons to talk to, as the difficulty demands. Flags 110 to 135 restore opened doors, pressed buttons
-- and finished boxes. The three difficulties do the same with more buttons, a second person or damage floors.

-- The message that the boss is beaten, then two pages for talks with persons: one about hurrying, one about a prize
-- for a good time.
mswk61002 = "TALKFONT01/font00/I<12>"
mswk61003 = "TALKFONT02/font00/I<13>"
mswk61004 = "TALKFONT02/font00/I<14>"
local local_0
funcStartLayerSet()
-- Colours the stage's two lights, only if the light setting in the options is on.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.8,0.8,1.0>/V<0.8,0.8,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.18,0.26,0.08>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- Normal difficulty: two floor buttons, one person (Girumon), no damage floors.
if be:SYSgetDifficulty() == 0 then
    -- The last word is the sign on the closed door: SQ_CLEAR beat the enemies, SQ_BUTTON find the button, SQ_BOSS the
    -- boss is behind it.
    be:sd("MODELCTRL", "g_d1door", 0, "GENERATE", "V<20,10,300>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 1, "GENERATE", "V<220,10,300>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 2, "GENERATE", "V<80,10,200>/V<0,90,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d1door", 3, "GENERATE", "V<160,10,200>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d1door", 4, "GENERATE", "V<220,10,140>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 5, "GENERATE", "V<20,10,60>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d1door", 6, "GENERATE", "V<220,10,20>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 7, "GENERATE", "V<-80,10,-200>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 8, "GENERATE", "V<-60,10,-460>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d1door", 9, "GENERATE", "V<-60,10,-660>/V<0,0,0>/SQ_CLEAR")
    -- Buttons that open door 2 or door 5; which button does what depends on the difficulty.
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-5,10,120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<45,10,120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-60,10,-400>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-60,10,-400>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-60,10,-750>/V<0,0,0>")
    -- Wall switch that changes doors 2 and 3: an open one shuts, a shut one opens.
    be:sd("MODELCTRL", "g_dwbutton1", 0, "GENERATE", "V<120,10,185>/V<0,180,0>")
    -- Two wall switches that must be on together; then they take seconds off the timer.
    be:sd("MODELCTRL", "g_dwbutton2", 0, "GENERATE", "V<-235,10,-415>/V<0,180,0>")
    be:sd("MODELCTRL", "g_dwbutton2", 1, "GENERATE", "V<-205,10,-415>/V<0,180,0>")
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<95,10,-285>/V<0,90,0>")
    -- Box groups 1 to 8. Flags 116 to 123 mean that the group is finished; it is then not put here again.
    for ramNo = 1, 8 do
        if be:FLGisOn(ramNo + 115) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-E%02d", ramNo))
        end
    end
    -- Flags 124 and 125: buttons 0 and 1 are used up. SQ_SILENTON shows them pressed, SQ_POWERON ready to be pressed.
    if be:FLGisOn(124) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
    end
    if be:FLGisOn(125) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
    end
    -- Flags 131 and 132: wall switches g_dwbutton2 0 and 1 are on. If only one was, both now count as on, so they
    -- cannot be used any more.
    if be:FLGisOn(131) == 1 or be:FLGisOn(132) == 1 then
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
        be:FLGset(131, 1)
        be:FLGset(132, 1)
    end
    -- Flag 133: door 2 is open. The invisible wall in a door has the door's number plus 1.
    if be:FLGisOn(133) == 1 then
        be:sd("MODELCTRL", "g_d1door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    -- Flag 134: door 3 is open.
    if be:FLGisOn(134) == 1 then
        be:sd("MODELCTRL", "g_d1door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    end
    -- Flag 130: wall switch g_dwbutton1 is pressed and cannot be hit. It stays so only when doors 2 and 3 are both
    -- open.
    if be:FLGisOn(133) == 1 and be:FLGisOn(134) == 1 then
        be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON")
        be:FLGset(130, 1)
    else
        be:FLGset(130, 0)
    end
    -- Flag 135: door 5 was opened with the floor buttons.
    if be:FLGisOn(135) == 1 then
        be:sd("MODELCTRL", "g_d1door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    end
    -- Flags 110 to 114: enemy groups 1 to 5 are finished, which opened doors 0, 1, 4, 6 and 7 in this order.
    if be:FLGisOn(110) == 1 then
        be:sd("MODELCTRL", "g_d1door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(111) == 1 then
        be:sd("MODELCTRL", "g_d1door", 1, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(112) == 1 then
        be:sd("MODELCTRL", "g_d1door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
    if be:FLGisOn(113) == 1 then
        be:sd("MODELCTRL", "g_d1door", 6, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    end
    if be:FLGisOn(114) == 1 then
        be:sd("MODELCTRL", "g_d1door", 7, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
    end
    -- Flag 115: the boss Mammos is beaten, so door 9 is open.
    if be:FLGisOn(115) == 1 then
        be:sd("MODELCTRL", "g_d1door", 9, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
    end
    -- Door 8, to the boss, always starts open. It shuts in his entrance scene and opens again when he dies.
    be:sd("MODELCTRL", "g_d1door", 8, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
    -- The return gate is switched on from the start.
    be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- Hard: the same doors and flags, but four floor buttons and a second person, Vmon.
elseif be:SYSgetDifficulty() == 1 then
    be:sd("MODELCTRL", "g_d1door", 0, "GENERATE", "V<20,10,300>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 1, "GENERATE", "V<220,10,300>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 2, "GENERATE", "V<80,10,200>/V<0,90,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d1door", 3, "GENERATE", "V<160,10,200>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d1door", 4, "GENERATE", "V<220,10,140>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 5, "GENERATE", "V<20,10,60>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d1door", 6, "GENERATE", "V<220,10,20>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 7, "GENERATE", "V<-80,10,-200>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 8, "GENERATE", "V<-60,10,-460>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d1door", 9, "GENERATE", "V<-60,10,-660>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-5,10,120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<45,10,120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-5,10,160>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<45,10,160>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-60,10,-400>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-60,10,-400>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-60,10,-750>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dwbutton1", 0, "GENERATE", "V<120,10,185>/V<0,180,0>")
    be:sd("MODELCTRL", "g_dwbutton2", 0, "GENERATE", "V<-235,10,-415>/V<0,180,0>")
    be:sd("MODELCTRL", "g_dwbutton2", 1, "GENERATE", "V<-205,10,-415>/V<0,180,0>")
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<95,10,-285>/V<0,90,0>")
    be:sd("MODELCTRL", "n_vmon", 0, "GENERATE", "V<-180,10,-400>/V<0,-45,0>")
    for ramNo = 1, 8 do
        if be:FLGisOn(ramNo + 115) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-H%02d", ramNo))
        end
    end
    -- Flags 124 to 127: floor buttons 0 to 3 are used up.
    for ramNo = 0, 3 do
        if be:FLGisOn(124 + ramNo) == 1 then
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_SILENTON")
        else
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_POWERON")
        end
    end
    if be:FLGisOn(131) == 1 or be:FLGisOn(132) == 1 then
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
        be:FLGset(131, 1)
        be:FLGset(132, 1)
    end
    if be:FLGisOn(133) == 1 then
        be:sd("MODELCTRL", "g_d1door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    if be:FLGisOn(134) == 1 then
        be:sd("MODELCTRL", "g_d1door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    end
    if be:FLGisOn(133) == 1 and be:FLGisOn(134) == 1 then
        be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON")
        be:FLGset(130, 1)
    else
        be:FLGset(130, 0)
    end
    if be:FLGisOn(135) == 1 then
        be:sd("MODELCTRL", "g_d1door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    end
    if be:FLGisOn(110) == 1 then
        be:sd("MODELCTRL", "g_d1door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(111) == 1 then
        be:sd("MODELCTRL", "g_d1door", 1, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(112) == 1 then
        be:sd("MODELCTRL", "g_d1door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
    if be:FLGisOn(113) == 1 then
        be:sd("MODELCTRL", "g_d1door", 6, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    end
    if be:FLGisOn(114) == 1 then
        be:sd("MODELCTRL", "g_d1door", 7, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
    end
    if be:FLGisOn(115) == 1 then
        be:sd("MODELCTRL", "g_d1door", 9, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
    end
    be:sd("MODELCTRL", "g_d1door", 8, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- Very hard: six floor buttons, both persons, and damage floors.
elseif be:SYSgetDifficulty() == 2 then
    be:sd("MODELCTRL", "g_d1door", 0, "GENERATE", "V<20,10,300>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 1, "GENERATE", "V<220,10,300>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 2, "GENERATE", "V<80,10,200>/V<0,90,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d1door", 3, "GENERATE", "V<160,10,200>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d1door", 4, "GENERATE", "V<220,10,140>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 5, "GENERATE", "V<20,10,60>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d1door", 6, "GENERATE", "V<220,10,20>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 7, "GENERATE", "V<-80,10,-200>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 8, "GENERATE", "V<-60,10,-460>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d1door", 9, "GENERATE", "V<-60,10,-660>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-5,10,120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<45,10,120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-5,10,160>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<45,10,160>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 4, "GENERATE", "V<-5,10,200>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 5, "GENERATE", "V<45,10,200>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-60,10,-400>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-60,10,-400>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-60,10,-750>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dwbutton1", 0, "GENERATE", "V<120,10,185>/V<0,180,0>")
    be:sd("MODELCTRL", "g_dwbutton2", 0, "GENERATE", "V<-235,10,-415>/V<0,180,0>")
    be:sd("MODELCTRL", "g_dwbutton2", 1, "GENERATE", "V<-205,10,-415>/V<0,180,0>")
    -- Six damage floors near the g_dwbutton2 wall switches. They are on only while a player is in the area of
    -- matt01.lua.
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-240,10,-400>/V<0,0,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<-220,10,-400>/V<0,0,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<-200,10,-400>/V<0,0,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<-240,10,-380>/V<0,0,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<-220,10,-380>/V<0,0,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 5, "GENERATE", "V<-200,10,-380>/V<0,0,0>")
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<95,10,-285>/V<0,90,0>")
    be:sd("MODELCTRL", "n_vmon", 0, "GENERATE", "V<-180,10,-400>/V<0,0,0>")
    for ramNo = 1, 8 do
        if be:FLGisOn(ramNo + 115) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-V%02d", ramNo))
        end
    end
    -- Flags 124 to 129: floor buttons 0 to 5 are used up.
    for ramNo = 0, 5 do
        if be:FLGisOn(124 + ramNo) == 1 then
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_SILENTON")
        else
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_POWERON")
        end
    end
    if be:FLGisOn(131) == 1 or be:FLGisOn(132) == 1 then
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
        be:FLGset(131, 1)
        be:FLGset(132, 1)
    end
    if be:FLGisOn(133) == 1 then
        be:sd("MODELCTRL", "g_d1door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    if be:FLGisOn(134) == 1 then
        be:sd("MODELCTRL", "g_d1door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    end
    if be:FLGisOn(133) == 1 and be:FLGisOn(134) == 1 then
        be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON")
        be:FLGset(130, 1)
    else
        be:FLGset(130, 0)
    end
    if be:FLGisOn(135) == 1 then
        be:sd("MODELCTRL", "g_d1door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    end
    if be:FLGisOn(110) == 1 then
        be:sd("MODELCTRL", "g_d1door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(111) == 1 then
        be:sd("MODELCTRL", "g_d1door", 1, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(112) == 1 then
        be:sd("MODELCTRL", "g_d1door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
    if be:FLGisOn(113) == 1 then
        be:sd("MODELCTRL", "g_d1door", 6, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    end
    if be:FLGisOn(114) == 1 then
        be:sd("MODELCTRL", "g_d1door", 7, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
    end
    if be:FLGisOn(115) == 1 then
        be:sd("MODELCTRL", "g_d1door", 9, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
    end
    be:sd("MODELCTRL", "g_d1door", 8, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
else
    -- Developers' warning about an unexpected difficulty; it is never shown.
    be:MsgBox("エラー：難易度が想定外です。")
end
-- The picture is dark at once; first.lua fades it in when the stage begins.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
