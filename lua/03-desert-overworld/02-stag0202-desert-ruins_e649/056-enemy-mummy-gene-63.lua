-- mata01.lua
-- Runs when a player enters or leaves its area. The first time all players stand in it together, all Mummymon and
-- Tyrannomon in the stage vanish and enemy group 63 starts in their place. The variable g_IFLG01 keeps this from
-- happening again during the same visit. What group 63 contains is not known here.
if be:MATisAllPlayer() == 1 and g_IFLG01 ~= 1 then
    be:sd("ENEMY", "e_mummy", -1, "SQ_ERAS")
    be:sd("ENEMY", "e_tyrano", -1, "SQ_ERAS")
    be:sd("GENERATER", nil, -1, "START", "GENE-63")
    g_IFLG01 = 1
end
