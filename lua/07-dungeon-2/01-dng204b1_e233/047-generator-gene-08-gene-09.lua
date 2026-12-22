-- matg06.lua
-- When a player enters the area, takes away enemy groups 3, 5 and 11 and starts group 8, or group 9 if flag 107
-- (group 8 finished) is on and flag 108 (group 9 finished) is not. When nobody is left in it, no more of 8 and 9
-- come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    if be:FLGisOn(107) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    elseif be:FLGisOn(108) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-09", 1)
end
