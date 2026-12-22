-- gene00.lua
-- Runs when enemy group 0 is finished and notes that. If group 19 is already finished too, opens breaking gates 0 and
-- 2 and, 75 frames later, lets players pass their invisible walls.
g_lFLG01 = 1
if g_lFLG00 == 1 then
    be:sd("MODELCTRL", "g_breakinggatez05", 0, "SQ_SWON")
    be:sd("MODELCTRL", "g_breakinggatez05", 2, "SQ_SWON")
    be:sd("HITLANDMODEL", "hitbreakinggatez050", 0, "OFFHIT", 75)
    be:sd("HITLANDMODEL", "hitbreakinggatez052", 0, "OFFHIT", 75)
end
