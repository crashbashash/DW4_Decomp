-- matg08.lua
-- Restarts enemy groups 42 to 45 and 90 to 93 when all players are in the area; otherwise stops them, so that no more
-- enemies come from them.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-42")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-43")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-44")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-45")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-90")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-91")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-92")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-93")
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-42")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-43")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-44")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-45")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-90")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-91")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-92")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-93")
end
