-- cal_e_infermo.lua
-- Called by the sequence SQ_PART of the enemy e_infermo: makes another copy of it at the same place, facing the same
-- way, with the same row in the table of enemies and the same HP as the caller has now. The new copy begins with the
-- sequence SQ_ENJOY.

-- -2 in place of the copy's number means the first copy of the model that is not running. After SQ_ENJOY come table
-- row, HP, place and direction.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
