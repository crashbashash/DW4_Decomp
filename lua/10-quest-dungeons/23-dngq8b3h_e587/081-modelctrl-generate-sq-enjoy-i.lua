-- cal_e_infermo.lua
-- Called by a sequence of the enemy Infermo: sends its model a request to appear playing the sequence SQ_ENJOY, with
-- its present record number, HP, position and rotation.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
