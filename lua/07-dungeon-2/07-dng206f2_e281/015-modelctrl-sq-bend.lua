-- bck_e_pharaoh.lua
-- Called by a sequence of the Pharaohmon enemy: if it is not bound, it goes into its bend sequence, otherwise it goes
-- back to standing.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
