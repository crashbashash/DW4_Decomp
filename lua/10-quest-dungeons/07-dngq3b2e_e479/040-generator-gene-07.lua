-- matg05.lua
-- When a player enters the area, takes enemy group 5 away and starts group 7, the latter only once flag 121 (set
-- after the offering at the pedestal) is on and while flag 128 (group 7 finished) is off.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(121) == 1 and be:FLGisOn(128) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
end
