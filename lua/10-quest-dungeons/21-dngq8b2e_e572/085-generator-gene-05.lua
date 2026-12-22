-- matg05.lua
-- When a player enters or leaves this area and somebody is in it, starts enemy group 5, unless flag 148 is on. That
-- flag is set when group 5 is finished, so the group does not come again.
if be:MATisPlayer() == 1 and be:FLGisOn(148) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-05")
end
