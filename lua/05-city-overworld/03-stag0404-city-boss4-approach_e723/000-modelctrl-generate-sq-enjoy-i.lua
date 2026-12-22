-- cal_e_infermo.lua
-- Called by a sequence of the Infermo enemy: generates another model of the same name in the sequence SQ_ENJOY, with
-- the caller's record number, HP, position and direction.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
