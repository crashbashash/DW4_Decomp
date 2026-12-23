-- matg14.lua
-- Starts enemy group 14 when a player is in its area, only on very hard and only while flag 121 is on, the way back
-- through the stage against the clock. No script of this stage sets flag 121. Flag 113, set when the group is
-- finished, keeps it from coming again.
if be:SYSgetDifficulty() == 2 and be:MATisPlayer() == 1 and be:FLGisOn(121) == 1 and be:FLGisOn(113) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-14")
end
