-- hit_g_dbutton2.lua
-- Runs when a g_dbutton2, the floor button used with several players, is switched on. Sets the flag of its number
-- (160 to 163 for buttons 0 to 3); off_g_dbutton2.lua clears it when the button goes off, so all four must be on at
-- once. The last one closes door 5 and opens door 6, which the stage start then shows as already open.
be:MDLsetDMGTurn(0)
-- 1 when this call has just switched a button on that was off before.
local local_0 = 0
-- The g_dbutton1 buttons 0 to 3 set the same four flags, so both sorts count together.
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
end
-- Four flags on plus the 1 of this call make 5: this button was the last one missing. If all were on already the sum
-- is 4 and nothing happens again.
if local_0 + be:FLGisOn(160) + be:FLGisOn(161) + be:FLGisOn(162) + be:FLGisOn(163) == 5 then
    -- Buttons 1 and 2 loop from two players on, 3 from three, 0 only with four. SQ_ONLOOP is played by name; what it
    -- looks like is not shown here.
    if be:SYSgetPlayerNinzu() == 4 then
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
    end
    if be:SYSgetPlayerNinzu() >= 3 then
        be:sd("MODELCTRL", "g_dbutton2", 3, "SQ_ONLOOP")
    end
    if be:SYSgetPlayerNinzu() >= 2 then
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_ONLOOP")
    end
    -- Door 5 closes and its invisible wall (doorwall06) blocks again. Why it closes is not known.
    be:sd("MODELCTRL", "g_d2door", 5, "SQ_SWOF", 15)
    be:sd("HITLANDMODEL", "doorwall06", 0, "ONHIT")
    -- Notes that door 5 is closed: matt01.lua opens it again when a player enters its area.
    g_door06 = 0
    -- Door 6 opens half a second later; soon after, its invisible wall lets the players through.
    be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
end
