-- matg10.lua
-- Starts enemy group 10 while a player is in the area and lets no more of it come when nobody is. Once flag 129 (set
-- when group 10 is finished) is on, a player's entry only switches the area off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(129) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10")
end
