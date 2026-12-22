-- matg09.lua
-- Starts enemy group 9 when a player is in its area, but only while flag 121 is on and flag 108 is off. Flag 108 is
-- set when the group is finished, so it does not come again.
if be:FLGisOn(121) == 1 and be:MATisPlayer() == 1 and be:FLGisOn(108) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-09")
end
