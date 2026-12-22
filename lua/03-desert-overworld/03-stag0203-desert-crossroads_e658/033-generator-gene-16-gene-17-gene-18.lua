-- matg03.lua
-- Restarts enemy groups 16 to 21 and 64 to 69 while all players are in this area; as soon as not everybody is inside,
-- no more of these enemies come.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-17")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-18")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-20")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-21")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-64")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-65")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-66")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-67")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-68")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-69")
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-16")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-17")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-18")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-19")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-20")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-21")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-64")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-65")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-66")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-67")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-68")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-69")
end
