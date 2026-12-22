-- gene06.lua
-- When enemy group 6 is finished, starts the group again as long as the g_d2dktower object still stands (flag 137
-- off). Once the tower has been destroyed, sets flag 125 instead, so that the group does not come again.
if be:FLGisOn(137) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-06", 1)
else
    be:FLGset(125, 1)
end
