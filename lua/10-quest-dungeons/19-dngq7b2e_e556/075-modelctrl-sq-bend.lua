-- bck_e_tonogeko.lua
-- Called by a sequence of the boss Tonogeko: makes him play his SQ_BEND sequence if he does not have the BIND status.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
