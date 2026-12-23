-- cal_e_infermo.lua
-- Called from the sequence SQ_PART of the enemy Infermo: it makes another copy of itself, at the same place, facing
-- the same way and with the same HP as it has now. The caller is not removed here.

-- The record number is its row in the table of enemies, so the copy is of the same kind. Number -2 means the first
-- copy of the model that is not running. What SQ_ENJOY shows is not known.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
