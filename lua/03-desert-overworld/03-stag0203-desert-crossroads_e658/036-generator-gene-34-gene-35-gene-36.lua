-- matg06.lua
-- Restarts enemy groups 34 to 37 and 82 to 85 while all players are in this area; as soon as not everybody is inside,
-- no more of these enemies come.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-34")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-35")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-36")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-37")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-82")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-83")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-84")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-85")
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-34")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-35")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-36")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-37")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-82")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-83")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-84")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-85")
end
