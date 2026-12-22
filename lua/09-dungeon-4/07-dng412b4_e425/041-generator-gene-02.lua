-- matg02.lua
-- Starts enemy group 2 when a player is in the area and takes groups 4 and 15 away; with nobody there, group 2 makes
-- no more. Flag 164, set when group 2 is finished, keeps it from coming again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(164) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
end
