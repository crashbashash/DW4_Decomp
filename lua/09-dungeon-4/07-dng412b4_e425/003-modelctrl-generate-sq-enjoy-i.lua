-- cal_e_infermo.lua
-- Called by a sequence of the enemy e_infermo; makes another copy of it appear at the same place and facing the same
-- way, with the caller's record number and current HP, starting in the sequence SQ_ENJOY.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
