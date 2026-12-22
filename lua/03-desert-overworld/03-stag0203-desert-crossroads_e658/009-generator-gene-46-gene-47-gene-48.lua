-- matg09.lua
-- Restarts enemy groups 46 to 49 and 94 to 97 when all players are in the area; otherwise stops them, so that no more
-- enemies come from them.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-46")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-47")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-48")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-49")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-94")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-95")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-96")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-97")
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-46")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-47")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-48")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-49")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-94")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-95")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-96")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-97")
end
