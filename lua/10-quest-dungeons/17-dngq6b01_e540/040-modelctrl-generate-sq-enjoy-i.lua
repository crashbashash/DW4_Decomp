-- cal_e_infermo.lua
-- Makes another copy of the enemy Infermo, called from its sequence SQ_PART. The new one appears at the same place
-- and in the same direction, with the same row in the table of enemies and the HP the first one has at that moment,
-- so that one enemy becomes two.

-- SQ_ENJOY is the sequence the copy begins with; then come its row in the table of enemies and its HP. The number -2
-- picks the first copy of the model that is not running.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
