-- gene40.lua
-- Runs when enemy group 40 is finished and starts group 170 as the next wave. Group 40 is one of those mate00.lua
-- takes away when the fight at the Stone Circle begins. Which enemies the two groups hold and where they stand is in
-- the stage's generator files, one for each difficulty. No flag is set and no door opened here; what the wave guards,
-- if anything, is not known.
be:sd("GENERATER", nil, -1, "START", "GENE-170")
