-- de4_f_devl22.lua
-- Called by the entry sequence of the boss model f_devl22: makes the Devimon part f_devl21 appear at the middle of
-- the arena, playing its own entry. It is handed the boss's row in the table of enemies and his current HP, so both
-- start with the same values. What f_devl21 looks like is not known.
be:sd("MODELCTRL", "f_devl21", 0, "GENERATE", "I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/V<0.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_ENTR")
