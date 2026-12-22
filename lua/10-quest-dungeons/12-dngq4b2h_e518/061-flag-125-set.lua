-- gene06.lua
-- When enemy group 6 is finished, restarts it as long as dark tower 0 stands (flag 137 off). Once the tower is
-- destroyed, sets flag 125 instead, so that the group does not come again.
if be:FLGisOn(137) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-06", 1)
else
    be:FLGset(125, 1)
end
