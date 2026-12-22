-- matg09.lua
-- When a player is in the area, takes enemy group 6 away and starts group 9. Flag 171, set when group 9 is finished,
-- keeps it from coming again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(171) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
end
