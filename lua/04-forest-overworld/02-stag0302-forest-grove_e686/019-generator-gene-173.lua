-- gene127.lua
-- Runs when enemy group 127 is finished and starts group 173 as the next wave. Group 173 also follows group 110 while
-- flag 64 is on (the ambush with Tonogekomon is still to come). Which enemies the groups hold is in the stage's
-- generator files.
be:sd("GENERATER", nil, -1, "START", "GENE-173")
