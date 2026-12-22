-- matg02.lua
-- Starts enemy group 3 when a player enters the area, but only once flag 121 (set after the offering at the pedestal)
-- is on and while flag 124 (group 3 finished) is off.
if be:FLGisOn(121) == 1 and be:MATisPlayer() == 1 and be:FLGisOn(124) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-03")
end
