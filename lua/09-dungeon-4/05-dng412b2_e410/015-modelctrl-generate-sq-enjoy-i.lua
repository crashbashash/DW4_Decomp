-- cal_e_infermo.lua
-- When a sequence of the enemy Infermo calls it, makes another model of the same name appear at the same place and
-- facing the same way, in sequence SQ_ENJOY, and hands it the caller's record number and current HP.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
