-- off_g_darktower.lua
-- Runs when a dark tower's sequence for going off calls it: stops enemy groups 29 and 47, so that no more enemies
-- come from them. Those already there stay.
be:sd("GENERATER", nil, -1, "STOP", "GENE-29")
be:sd("GENERATER", nil, -1, "STOP", "GENE-47")
