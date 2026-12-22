-- matg06.lua
-- Starts enemy group 7 when a player is in the area and stops new ones from coming when nobody is. Once flag 106
-- shows that group 7 was finished, which also has door 0 open, it no longer starts the group and switches the area
-- off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(106) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07")
end
