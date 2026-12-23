-- matg09.lua
-- When a player enters the area, starts enemy group 9 and plays the fire sequence of g_dbush02 object 0, unless flag
-- 123 shows that the group is already finished. Runs only once in each visit to the stage.
if be:MATisPlayer() == 1 then
    -- Flag 123 is set by gene09.lua when group 9 is finished.
    if be:FLGisOn(123) ~= 1 then
        -- One of the g_dbush objects put up by start.lua. What SQ_FIRE shows, and how it belongs to the enemies'
        -- coming, is not known.
        be:sd("MODELCTRL", "g_dbush02", 0, "SQ_FIRE")
        be:sd("GENERATER", nil, -1, "START", "GENE-09")
    end
    -- The area is dead for the rest of this visit, so the group is not started a second time.
    be:MATsetRun(0)
end
