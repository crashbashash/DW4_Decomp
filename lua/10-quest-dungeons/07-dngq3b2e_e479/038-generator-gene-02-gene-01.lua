-- matg01.lua
-- When a player enters the area, starts enemy group 2 while flag 121 is off, or group 1 once it is on, unless already
-- beaten (flags 123, 122), and takes groups 6, 7 and 8 away. When the area is left, no more of the group come.
if be:FLGisOn(121) ~= 1 then
    if be:MATisPlayer() == 1 then
        if be:FLGisOn(123) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
        end
    else
        be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
    end
elseif be:MATisPlayer() == 1 then
    if be:FLGisOn(122) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01", 1)
end
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
end
