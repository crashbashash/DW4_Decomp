-- matg01.lua
-- Starts enemy group 1 when a player is in its area, unless flag 187 is set, which happens when the group is
-- finished; so a beaten group does not come again.
if be:MATisPlayer() == 1 and be:FLGisOn(187) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-01")
end
