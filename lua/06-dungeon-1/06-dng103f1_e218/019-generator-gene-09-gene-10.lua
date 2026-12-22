-- matg09.lua
-- When a player enters the area, takes groups 2, 3, 6, 7, 12 and 13 away and starts enemy group 9, or group 10 once
-- flag 108 (group 9 finished) is on, until flag 109 (group 10 finished) is set. When the area is empty, both groups
-- stop.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    if be:FLGisOn(108) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    elseif be:FLGisOn(109) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-09", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
end
