-- gen_e_mecha4bs.lua
-- Called by a sequence of an e_mecha4bs enemy: counts one e_mecha4bs fewer and one f_devl1b more, and restarts the
-- one of the enemy groups 1 to 4 that belongs to the place where the f_devl1c model appeared.
g_mecha4live = g_mecha4live + -1
g_devl1blive = g_devl1blive + 1
if g_UFOPos == 0 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-01")
elseif g_UFOPos == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-02")
elseif g_UFOPos == 2 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-03")
elseif g_UFOPos == 3 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-04")
end
