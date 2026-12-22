-- matg01.lua
-- Starts enemy group 1 when a player is in the area, unless flag 187 is on; that flag is set when the group is
-- finished, so it does not come again.
if be:MATisPlayer() == 1 and be:FLGisOn(187) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-01")
end
