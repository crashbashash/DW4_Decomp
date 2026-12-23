-- gene139.lua
-- Runs when enemy group 139 is finished and starts group 131, the next step towards the boss: when 131 is finished
-- too, gene131.lua starts one of five groups at random and shows the HP bar of Tonogekomon.
be:sd("GENERATER", nil, -1, "START", "GENE-131")
