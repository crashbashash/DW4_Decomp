-- gbox07.lua
-- When box group 7 is finished, starts enemy group 9 unless flag 219 (set when that group is finished) is on, and
-- sets flag 235.
if be:FLGisOn(219) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-09")
end
be:FLGset(235, 1)
