-- bck_e_pharaoh.lua
-- Called by Pharaohmon's sequence SQ_BINDCK to choose what comes next. If it is not bound, it plays SQ_BEND, with
-- which a boss takes up its usual way of moving again and stands; while it is still bound, it only stands in SQ_WAIT.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
