-- cal_e_infermo.lua
-- Called by a sequence of the enemy Infermo: makes another model of the same name appear at its place, facing the
-- same way, with the same record number and current HP, in the sequence SQ_ENJOY.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
