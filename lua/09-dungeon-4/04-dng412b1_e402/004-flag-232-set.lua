-- gbox04.lua
-- When box group 4 is finished, starts enemy group 9 unless flag 219 (set when that group is finished) is on, and
-- sets flag 232. The stage's start clears flag 232 again as long as flag 219 is off.
if be:FLGisOn(219) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-09")
end
be:FLGset(232, 1)
