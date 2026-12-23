-- cal_e_infermo.lua
-- Called by the sequence SQ_PART of the enemy e_infermo, which multiplies in this way: another copy appears at the
-- same place, facing the same way. It begins with SQ_ENJOY and gets the same row in the table of enemies and the HP
-- the first one has left.

-- The number -2 means the first copy of the model that is not in use. The values are: first sequence, row in the
-- table of enemies, HP, place, direction.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
