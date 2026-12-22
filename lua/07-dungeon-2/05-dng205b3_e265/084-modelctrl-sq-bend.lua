-- bck_e_pharaoh.lua
-- Called by a sequence of the enemy Pharaoh: if it is no longer bound, plays its sequence SQ_BEND, which seems to be
-- the end of the bind; if it is still bound, plays its standing sequence.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
