-- matg04.lua
-- Restarts enemy groups 22 to 27 and 70 to 75 while all players are in this area; as soon as not everybody is inside,
-- no more of these enemies come.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-22")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-23")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-24")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-25")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-26")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-27")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-70")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-71")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-72")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-73")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-74")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-75")
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-22")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-23")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-24")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-25")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-26")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-27")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-70")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-71")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-72")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-73")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-74")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-75")
end
