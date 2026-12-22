-- bck_e_ldknight.lua
-- Called by a sequence of the enemy e_ldknight: makes that copy of the enemy play its switch-off sequence, unless it
-- has the status BIND.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
end
