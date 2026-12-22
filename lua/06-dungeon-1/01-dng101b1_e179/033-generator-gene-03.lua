-- matg03.lua
-- Starts enemy group 3 while a player is in the area and lets no more come once nobody is. With flag 102 on, set when
-- the group is finished, it is not started again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03")
end
