-- cal_e_infermo.lua
-- Called by the sequence SQ_PART of the enemy Infermo: makes another copy of it appear at the same place and in the
-- same direction, with the same HP as it has now. The new copy starts with the sequence SQ_ENJOY. What that shows is
-- not known.

-- Values: first sequence, row in the table of enemies, HP, place, direction. The number -2 stands for the first copy
-- of the model that is not running.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
