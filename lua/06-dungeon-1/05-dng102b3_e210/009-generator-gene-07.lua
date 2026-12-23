-- matg07.lua
-- When a player enters the area, starts enemy group 7 and plays the SQ_FIRE sequence on bush 9 of the model
-- g_dbush02, unless the group was already finished (flag 145, set by gene07.lua). It does this once per visit. What
-- SQ_FIRE looks like is not known; it is sent together with the start of the enemies.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(145) ~= 1 then
        be:sd("MODELCTRL", "g_dbush02", 9, "SQ_FIRE")
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    end
    -- The area is dead from now on: this script does not run again in this stay unless something switches the area on
    -- again.
    be:MATsetRun(0)
end
