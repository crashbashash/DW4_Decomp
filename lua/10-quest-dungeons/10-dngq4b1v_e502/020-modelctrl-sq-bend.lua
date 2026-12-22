-- bck_e_pharaoh.lua
-- Called by a sequence of the Pharaoh enemy: if he is no longer under the bind status, plays the sequence SQ_BEND; if
-- he still is, puts him back into his standing sequence.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
