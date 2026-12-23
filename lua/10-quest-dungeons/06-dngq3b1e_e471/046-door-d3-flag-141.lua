-- matt02.lua
-- Shuts door 6 and makes its invisible wall solid when a player is in the area after button 2 has been hit (flag
-- 116), which had opened that door. Sets flag 141 so that this happens only once and the door is not put back to open
-- when the stage starts. Where the door leads and why it shuts is not known.

-- Flag 116: button 2 was hit and opened door 6. Flag 141: the door has been shut again.
if be:MATisPlayer() == 1 and be:FLGisOn(116) == 1 and be:FLGisOn(141) ~= 1 then
    be:sd("MODELCTRL", "g_d3door", 6, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall07", 0, "ONHIT")
    -- No script of this stage clears flag 141, and button 2 works only once, so nothing known here opens the door
    -- again.
    be:FLGset(141, 1)
    -- The area is dead for the rest of this stay.
    be:MATsetRun(0)
end
