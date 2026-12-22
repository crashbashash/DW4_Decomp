-- bck_e_mammos.lua
-- Called from a sequence of the boss Mammos: makes him play his switch-on sequence, unless he has the status BIND.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_SWON")
end
