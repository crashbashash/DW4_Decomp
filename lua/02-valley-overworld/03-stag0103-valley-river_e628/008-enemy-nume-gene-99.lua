-- matb12.lua
-- When a player is in the area, removes the Nume present and starts enemy groups 99, 106, 110, 115, 119 and 122 a
-- second later. The guard against repeats checks g_IFLG23 but sets g_lFLG23, so it does not work.
if be:MATisPlayer() == 1 and g_IFLG23 ~= 1 then
    g_lFLG23 = 1
    be:sd("ENEMY", "e_nume", -1, "SQ_ERAS")
    be:sd("GENERATER", nil, -1, "START", "GENE-99", 60)
    be:sd("GENERATER", nil, -1, "START", "GENE-106", 60)
    be:sd("GENERATER", nil, -1, "START", "GENE-110", 60)
    be:sd("GENERATER", nil, -1, "START", "GENE-115", 60)
    be:sd("GENERATER", nil, -1, "START", "GENE-119", 60)
    be:sd("GENERATER", nil, -1, "START", "GENE-122", 60)
end
