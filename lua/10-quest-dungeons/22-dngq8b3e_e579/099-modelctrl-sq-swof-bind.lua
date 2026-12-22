-- bck_e_ldknight.lua
-- Called by a sequence of the boss e_ldknight: puts the boss into its switch-off sequence (SQ_SWOF), unless it is in
-- the status BIND.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
end
