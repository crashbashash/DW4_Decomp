-- bck_e_infermo.lua
-- Called by a sequence of the enemy Infermo: makes it play its bend sequence, unless it is bound at that moment.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
