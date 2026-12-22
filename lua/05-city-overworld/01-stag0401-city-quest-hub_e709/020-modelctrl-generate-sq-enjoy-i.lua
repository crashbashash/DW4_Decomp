-- cal_e_infermo.lua
-- Called by a sequence of the enemy Infermo: makes another Infermo appear at the same place, facing the same way and
-- with the same HP as the one that called.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
