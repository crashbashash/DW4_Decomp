-- bck_e_pharaoh.lua
-- Called by Pharaohmon's sequence SQ_BINDCK to decide how it goes on. If it is not bound, it plays SQ_BEND, which
-- shows nothing but makes it take up its usual way of moving again. If it is still bound, it only stands and waits.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
