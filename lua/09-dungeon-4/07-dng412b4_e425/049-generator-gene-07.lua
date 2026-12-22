-- matg07.lua
-- Starts enemy group 7 when a player is in the area and takes groups 10 and 11 away; with nobody there, group 7 makes
-- no more. Flag 169, set when group 7 is finished, keeps it from coming again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    if be:FLGisOn(169) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
end
