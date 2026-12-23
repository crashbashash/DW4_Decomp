-- mata03.lua
-- Runs when a player enters or leaves its area. The first time all players stand in it together, enemy group 69
-- starts; the variable g_IFLG03 keeps it from starting again during the same visit. What group 69 contains is not
-- known here.
if be:MATisAllPlayer() == 1 and g_IFLG03 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-69")
    g_IFLG03 = 1
end
