-- gene19.lua
-- Runs when enemy group 19 is finished and starts group 169 as the next wave. Group 19 is one of those mate00.lua
-- takes away when the ambush with Tonogekomon begins. Which enemies the groups hold is in the stage's generator
-- files.
be:sd("GENERATER", nil, -1, "START", "GENE-169")
