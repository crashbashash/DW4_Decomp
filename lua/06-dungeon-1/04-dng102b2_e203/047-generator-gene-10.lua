-- matg10.lua
-- When a player enters the area, starts enemy group 10 and plays the fire sequence of g_dbush01 object 3, unless flag
-- 124 shows that the group is already finished. Runs only once in each visit to the stage.
if be:MATisPlayer() == 1 then
    -- Flag 124 is set by gene10.lua when group 10 is finished.
    if be:FLGisOn(124) ~= 1 then
        -- One of the g_dbush objects put up by start.lua. What SQ_FIRE shows, and why it is object 3, is not known.
        be:sd("MODELCTRL", "g_dbush01", 3, "SQ_FIRE")
        be:sd("GENERATER", nil, -1, "START", "GENE-10")
    end
    -- The area is dead for the rest of this visit, so the group is not started a second time.
    be:MATsetRun(0)
end
