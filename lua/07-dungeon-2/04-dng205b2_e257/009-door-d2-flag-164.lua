-- hit_g_dbutton1.lua
-- Runs when a g_dbutton1 button is hit. Buttons 0 to 3 set flags 160 to 163 (button is on); once all four are on,
-- door 5 closes and door 6 opens. Button 4 works alone: it opens door 9 and sets flag 164, by which the stage start
-- shows that door open.
be:MDLsetDMGTurn(0)
-- local_0 becomes 1 only if this hit has just switched on one of buttons 0 to 3.
local local_0 = 0
if be:MDLgetRamNo() == 0 and be:FLGisOn(160) == 0 then
    local_0 = 1
    be:FLGset(160, 1)
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(161) == 0 then
    local_0 = 1
    be:FLGset(161, 1)
elseif be:MDLgetRamNo() == 2 and be:FLGisOn(162) == 0 then
    local_0 = 1
    be:FLGset(162, 1)
elseif be:MDLgetRamNo() == 3 and be:FLGisOn(163) == 0 then
    local_0 = 1
    be:FLGset(163, 1)
-- Button 4: door 9 opens and its invisible wall goes. Flag 164 keeps both that way on a later visit.
elseif be:MDLgetRamNo() == 4 and be:FLGisOn(164) == 0 then
    be:sd("MODELCTRL", "g_d2door", 9, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
    be:FLGset(164, 1)
end
-- Four flags plus local_0 make 5: all four buttons are on and this hit was the last one needed, so it happens only
-- once.
if local_0 + be:FLGisOn(160) + be:FLGisOn(161) + be:FLGisOn(162) + be:FLGisOn(163) == 5 then
    -- g_dbutton2 are the floor buttons for several players; they share flags 160 to 163. Those in use, by who plays,
    -- get SQ_ONLOOP.
    if be:SYSisJoinPlayer(3) == 1 then
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
    end
    if be:SYSisJoinPlayer(2) == 1 then
        be:sd("MODELCTRL", "g_dbutton2", 3, "SQ_ONLOOP")
    end
    if be:SYSisJoinPlayer(1) == 1 then
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_ONLOOP")
    end
    -- Door 5 closes and its invisible wall is back.
    be:sd("MODELCTRL", "g_d2door", 5, "SQ_SWOF", 15)
    be:sd("HITLANDMODEL", "doorwall06", 0, "ONHIT")
    -- g_door06 remembers whether door 5 is open; at 0, matt01.lua opens it again when a player enters its area.
    g_door06 = 0
    -- Door 6, the goal of the four buttons, opens.
    be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
end
