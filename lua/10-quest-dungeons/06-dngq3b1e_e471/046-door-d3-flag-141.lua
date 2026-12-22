-- matt02.lua
-- Shuts door 6 and makes its invisible wall solid when a player is in the area after button 2 has been hit (flag
-- 116). Sets flag 141 so that this happens only once and the door is not put back to open when the stage starts.
if be:MATisPlayer() == 1 and be:FLGisOn(116) == 1 and be:FLGisOn(141) ~= 1 then
    be:sd("MODELCTRL", "g_d3door", 6, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall07", 0, "ONHIT")
    be:FLGset(141, 1)
    be:MATsetRun(0)
end
