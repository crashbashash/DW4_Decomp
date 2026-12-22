-- matg01.lua
-- Starts enemy group 1 when a player is in this area and takes group 2 away; when nobody is left inside, group 1
-- makes no more enemies. Flag 100, set when group 1 is finished, keeps it from coming again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01", 1)
end
