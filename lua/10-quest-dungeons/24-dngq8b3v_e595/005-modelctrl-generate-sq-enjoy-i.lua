-- cal_e_infermo.lua
-- Called by the sequence SQ_PART of the enemy Infermo: it makes another copy of itself at its own place, facing the
-- same way and with the HP it has at that moment. So one enemy becomes two.

-- The record number is the row in the table of enemies, so the copy is the same kind of enemy. The number -2 means
-- the first copy of the model that is not running.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
