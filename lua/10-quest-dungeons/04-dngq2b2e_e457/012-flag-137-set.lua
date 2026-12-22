-- ded_g_d2dktower.lua
-- When the dark tower is destroyed, sets flag 137 and stops enemy groups 4, 9 and 10 from sending more enemies. Flags
-- 123, 128 and 129 mark the three groups as finished.
be:FLGset(137, 1)
be:FLGset(123, 1)
be:FLGset(128, 1)
be:FLGset(129, 1)
be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
be:sd("GENERATER", nil, -1, "STOP", "GENE-09")
be:sd("GENERATER", nil, -1, "STOP", "GENE-10")
