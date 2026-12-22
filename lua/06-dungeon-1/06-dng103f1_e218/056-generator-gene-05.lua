-- matg05.lua
-- When a player enters the area, takes away enemy groups 3, 7 and 11 and starts group 5, unless flag 104 (set when
-- group 5 is finished) is on, so a beaten group does not return. When nobody is left in the area, no more of group 5
-- come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    if be:FLGisOn(104) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
