-- cal_e_infermo.lua
-- Called by a sequence of the enemy Infermon: creates another model of the same kind at its place and facing,
-- starting in the sequence SQ_ENJOY and handed the caller's record number and current HP.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
