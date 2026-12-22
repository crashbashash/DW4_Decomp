-- matg01.lua
-- When a player is in the area, takes enemy groups 5 and 7 away and starts group 1, or group 2 once flag 100 (group 1
-- finished) is set; neither comes after flag 101 (group 2 finished). With nobody there, no more of groups 1 and 2
-- come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    elseif be:FLGisOn(101) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02")
end
