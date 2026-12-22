-- matg01.lua
-- When a player is in the area, starts enemy group 1, as long as flag 187 (set when that group is finished) is off.
if be:MATisPlayer() == 1 and be:FLGisOn(187) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-01")
end
