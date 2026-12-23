-- matt04.lua
-- When a player enters the area, takes away enemy groups 3, 4, 5, 7, 9 and 10, which still count as to come, and
-- switches fire floor 1 on. A group not yet finished starts again when a player enters its own area (matg03, matg04
-- and so on). When nobody is in the area, the fire floor is switched off. Where the area lies is not known from the
-- scripts.
if be:MATisPlayer() == 1 then
    -- Living enemies of these groups vanish too. Groups 1, 2, 6 and 8 are left alone; why just these is not known.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    -- The floor's waiting sequence goes on from its label ON, with fire; OFF below is without.
    be:sd("MODELCTRL", "g_dfirefloor", 1, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dfirefloor", 1, "SETLABEL", "SQ_WAIT/OFF")
end
