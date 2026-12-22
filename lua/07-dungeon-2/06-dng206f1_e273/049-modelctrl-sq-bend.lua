-- bck_e_pharaoh.lua
-- Called by a sequence of Pharaohmon to choose what it plays next: the sequence SQ_BEND if it is not bound, or
-- standing still if it is.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
