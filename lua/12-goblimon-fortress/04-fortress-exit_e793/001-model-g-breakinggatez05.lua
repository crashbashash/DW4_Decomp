-- gene22.lua
-- When enemy group 22 is finished, notes this in a variable of the stage; if group 27 is finished too, opens both
-- breaking gates and, 75 frames later, lets players pass their invisible walls.
g_lFLG00 = 1
if g_lFLG01 == 1 then
    be:sd("MODELCTRL", "g_breakinggatez05", 0, "SQ_SWON")
    be:sd("HITLANDMODEL", "hitbreakinggatez050", 0, "OFFHIT", 75)
    be:sd("MODELCTRL", "g_breakinggatez05", 1, "SQ_SWON")
    be:sd("HITLANDMODEL", "hitbreakinggatez051", 0, "OFFHIT", 75)
end
