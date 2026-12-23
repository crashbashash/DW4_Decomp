-- cal_e_infermo.lua
-- Called by the sequence SQ_PART of the enemy Infermo: the enemy makes another copy of itself at its own place and
-- facing. The copy begins with the sequence SQ_ENJOY, is of the same row in the table of enemies and has the HP the
-- first one has left, not full HP. What SQ_ENJOY looks like is not known.

-- -2 in place of the copy's number takes the first copy of the model that is not running. Handed over: row in the
-- enemy table, HP, place, direction.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
