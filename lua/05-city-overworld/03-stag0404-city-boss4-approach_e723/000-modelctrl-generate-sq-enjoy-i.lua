-- cal_e_infermo.lua
-- Called by the sequence SQ_PART of the enemy Infermo: it makes another copy of itself on the spot where it stands.
-- The copy gets the caller's row in the table of enemies, its present HP, its place and its direction, so it is the
-- same enemy and just as wounded. Nothing here removes the original; whether SQ_PART itself does so later is not
-- known.

-- The number -2 means the first copy of the model that is not running. The copy begins with the sequence SQ_ENJOY;
-- what that looks like is not known.
be:sd("MODELCTRL", be:MDLgetInfoName(), -2, "GENERATE", "SQ_ENJOY/I<" .. be:MDLgetRecNo() .. ">/I<" .. be:MDLgetHp() .. ">/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
