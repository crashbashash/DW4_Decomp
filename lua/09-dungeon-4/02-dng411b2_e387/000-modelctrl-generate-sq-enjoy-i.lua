-- cal_e_infermo.lua
-- Called by a sequence of the enemy Infermo: sends the model system a message to generate Infermo's own model with
-- the sequence SQ_ENJOY, handing over its record number, current HP, place and direction.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
