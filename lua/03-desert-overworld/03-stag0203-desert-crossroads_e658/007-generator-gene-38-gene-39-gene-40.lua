-- matg07.lua
-- Restarts enemy groups 38 to 41 and 86 to 89 when all players are in the area; otherwise stops them, so that no more
-- enemies come from them.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-38")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-39")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-40")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-41")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-86")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-87")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-88")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-89")
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-38")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-39")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-40")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-41")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-86")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-87")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-88")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-89")
end
