-- bck_e_pharaoh.lua
-- Called by a sequence of the enemy Pharaohmon (e_pharaoh): plays its SQ_BEND sequence, or makes it stand in its
-- waiting sequence if it has the BIND status.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
