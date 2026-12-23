-- cal_e_infermo.lua
-- Called by the sequence SQ_PART of the enemy Infermo, which divides: a copy of it appears at the same place, facing
-- the same way, with the same row in the table of enemies and the HP it has now. The script does not remove the first
-- one; the copy begins with the sequence SQ_ENJOY, whose look is not known.

-- -2 in place of a copy's number: the first copy of the model that is not running. The values: sequence, row in the
-- enemy table, HP, place, direction.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
