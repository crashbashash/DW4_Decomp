-- bck_e_infermo.lua
-- Plays the bend sequence (SQ_BEND) of the enemy Infermo when one of its sequences calls for it, unless that Infermo
-- has the status BIND.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
