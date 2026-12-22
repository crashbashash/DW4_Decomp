-- matg05.lua
-- Restarts enemy groups 28 to 33 and 76 to 81 while all players are in this area; as soon as not everybody is inside,
-- no more of these enemies come.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-28")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-29")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-30")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-31")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-32")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-33")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-76")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-77")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-78")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-79")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-80")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-81")
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-28")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-29")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-30")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-31")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-32")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-33")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-76")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-77")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-78")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-79")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-80")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-81")
end
