-- cal_e_infermo.lua
-- Called by the sequence SQ_PART of the enemy Infermo, with which it doubles itself: another Infermo appears at the
-- same place, facing the same way, with the same row in the table of enemies and the HP the first one has now. It
-- starts in the sequence SQ_ENJOY; what that looks like is not known.

-- The value is first sequence / row in the enemy table / HP / place / direction. The copy number -2 means the first
-- copy of the model that is not running.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
