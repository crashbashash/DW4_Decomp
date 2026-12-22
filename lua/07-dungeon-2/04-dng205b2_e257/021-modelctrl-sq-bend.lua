-- bck_e_pharaoh.lua
-- Called by a sequence of Pharaohmon to choose what it does next: it plays its bend sequence, or just stands if it is
-- bound at the moment.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
