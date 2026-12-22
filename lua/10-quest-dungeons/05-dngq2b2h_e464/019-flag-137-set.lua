-- ded_g_d2dktower.lua
-- Runs when the tower g_d2dktower is destroyed: stops enemy groups 4, 13 and 14 from making more enemies and sets
-- their flags 123, 132 and 133. Also sets flag 137, so that the tower does not appear again.
be:FLGset(137, 1)
be:FLGset(123, 1)
be:FLGset(132, 1)
be:FLGset(133, 1)
be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
be:sd("GENERATER", nil, -1, "STOP", "GENE-13")
be:sd("GENERATER", nil, -1, "STOP", "GENE-14")
