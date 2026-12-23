-- bck_e_ldknight.lua
-- Called by the standing and walking sequences of the boss e_ldknight (LordKnightmon). Unless the boss is bound
-- (status BIND), it plays SQ_SWOF, by its name 'switch off'; a bound boss is left as it is. What SQ_SWOF looks like
-- here, and whether it ends the shield that wht_e_ldknight.lua starts, is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
end
