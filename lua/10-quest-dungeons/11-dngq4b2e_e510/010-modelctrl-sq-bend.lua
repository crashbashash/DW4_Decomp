-- bck_e_pharaoh.lua
-- Called by a sequence of the pharaoh enemy: plays its SQ_BEND sequence if it does not have the BIND status,
-- otherwise puts it back to standing.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
