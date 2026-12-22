-- bck_e_pharaoh.lua
-- Called by a sequence of the Pharaohmon enemy: plays its SQ_BEND sequence, or lets it stand and wait if it is bound
-- at that moment.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
