-- matg02.lua
-- Starts enemy group 2 while a player is in the area and stops new ones from coming when nobody is. Once flag 140
-- (group 2 finished) is set, the area is switched off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(140) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02")
end
