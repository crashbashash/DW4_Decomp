-- matg05.lua
-- Starts enemy group 5 when a player is in the area and takes groups 1 and 3 away; with nobody there, group 5 makes
-- no more. Flag 167, set when group 5 is finished, keeps it from coming again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    if be:FLGisOn(167) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
