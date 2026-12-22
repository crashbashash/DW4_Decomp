-- bck_e_mammos.lua
-- Called by a sequence of the Mammos enemy: unless that Mammos has the status BIND, it is told to play its switch-on
-- sequence (SQ_SWON).
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_SWON")
end
