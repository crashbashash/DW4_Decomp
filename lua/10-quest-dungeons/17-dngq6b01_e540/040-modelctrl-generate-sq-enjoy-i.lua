-- cal_e_infermo.lua
-- Called from a sequence of the enemy Infermo: creates a model of the enemy's own kind at its place and direction,
-- with its record number and current HP, playing the 'enjoy' sequence.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
