-- gen_e_mecha4bs.lua
-- Called by the sequence SQ_EVOLUTION of an e_mecha4bs enemy, when it evolves into an f_devl1b, the model Devimon can
-- change over to at a fatal hit. Counts one e_mecha4bs fewer and one f_devl1b more, and restarts the enemy group (1
-- to 4) that belongs to the place where the f_devl1c model appeared.

-- e_mecha4bs still in play; set to 3 when Devimon summons them.
g_mecha4live = g_mecha4live + -1
-- Number of f_devl1b models in the fight.
g_devl1blive = g_devl1blive + 1
-- g_UFOPos: the one of four places over which f_devl1c was last made to appear, chosen at random; each has its own
-- group.
if g_UFOPos == 0 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-01")
elseif g_UFOPos == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-02")
elseif g_UFOPos == 2 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-03")
elseif g_UFOPos == 3 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-04")
end
