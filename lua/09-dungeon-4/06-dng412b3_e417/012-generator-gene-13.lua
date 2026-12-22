-- matg13.lua
-- Starts enemy group 13 when a player is in the area, as long as flag 112 (group 13 finished) is off, so that a
-- beaten group does not come again. Leaving the area does not stop the group.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(112) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13")
    else
        be:MATsetRun(0)
    end
end
