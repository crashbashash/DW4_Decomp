-- matg00.lua
-- Restarts enemy groups 0 and 1 while all players are in this area; as soon as not everybody is inside, no more of
-- these enemies come.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-00")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-01")
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-00")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
