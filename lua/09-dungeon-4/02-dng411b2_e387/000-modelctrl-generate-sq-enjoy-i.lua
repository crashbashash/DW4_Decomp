-- cal_e_infermo.lua
-- Called by Infermo's sequence SQ_PART: makes another copy of this enemy at the same place and facing the same way.
-- The copy has the same row in the table of enemies and the same current HP, so a wounded Infermo makes an equally
-- wounded copy.

-- -2 takes the first copy of the model that is not running. It begins with the sequence SQ_ENJOY; what that shows is
-- not known. The row says which enemy it is, and the HP follows it.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
