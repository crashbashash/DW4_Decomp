-- mata01.lua
-- When all players stand in the area, makes the Mummy and Tyrano enemies already there vanish and starts enemy group
-- 63. Happens only once per visit to the stage.
if be:MATisAllPlayer() == 1 and g_IFLG01 ~= 1 then
    be:sd("ENEMY", "e_mummy", -1, "SQ_ERAS")
    be:sd("ENEMY", "e_tyrano", -1, "SQ_ERAS")
    be:sd("GENERATER", nil, -1, "START", "GENE-63")
    g_IFLG01 = 1
end
