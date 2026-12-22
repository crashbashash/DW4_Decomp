-- cal_e_infermo.lua
-- Called from a sequence of the enemy e_infermo: creates another model of the same kind at its place and facing the
-- same way, handing over its record number and current HP and starting it in the SQ_ENJOY sequence.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
