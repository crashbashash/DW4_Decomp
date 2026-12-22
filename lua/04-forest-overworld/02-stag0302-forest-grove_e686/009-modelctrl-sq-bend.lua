-- bck_e_tonogeko.lua
-- Called by a sequence of Tonogeko: makes it play its SQ_BEND sequence, unless it is bound at that moment.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
