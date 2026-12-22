-- de4_f_devl22.lua
-- Called by a sequence of the boss model f_devl22: makes the Devimon part f_devl21 appear at the middle of the arena,
-- handing it the boss's own record number and current HP.
be:sd("MODELCTRL", "f_devl21", 0, "GENERATE", "I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/V<0.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_ENTR")
