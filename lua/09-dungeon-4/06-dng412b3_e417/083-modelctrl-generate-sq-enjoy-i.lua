-- cal_e_infermo.lua
-- Called by the sequence SQ_PART of the enemy e_infermo: it divides. A second e_infermo appears at the same place,
-- facing the same way, with the same row in the table of enemies and the HP this one has left. The new one begins
-- with the sequence SQ_ENJOY; what that looks like is not known.

-- The value holds: first sequence, row in the table of enemies, HP, place, direction. The number -2 stands for the
-- first copy of the model that is not running.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
