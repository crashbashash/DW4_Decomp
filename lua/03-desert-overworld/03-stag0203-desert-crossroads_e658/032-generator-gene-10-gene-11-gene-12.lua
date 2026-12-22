-- matg02.lua
-- Restarts enemy groups 10 to 15 and 58 to 63 while all players are in this area; as soon as not everybody is inside,
-- no more of these enemies come.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-10")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-11")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-12")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-13")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-14")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-15")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-58")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-59")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-60")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-61")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-62")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-63")
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-14")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-15")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-58")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-59")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-60")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-61")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-62")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-63")
end
