-- mata00.lua
-- The first time all players stand in the area together, makes all Mummymon and Tyrannomon vanish and starts enemy
-- group 61; a variable keeps it from happening again during the same visit.
if be:MATisAllPlayer() == 1 and g_IFLG00 ~= 1 then
    be:sd("ENEMY", "e_mummy", -1, "SQ_ERAS")
    be:sd("ENEMY", "e_tyrano", -1, "SQ_ERAS")
    be:sd("GENERATER", nil, -1, "START", "GENE-61")
    g_IFLG00 = 1
end
