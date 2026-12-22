-- bck_e_tonogeko.lua
-- Called by a sequence of the boss Tonogeko: makes him play his bend sequence (SQ_BEND), unless he has the status
-- BIND.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
