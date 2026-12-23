-- bck_e_pharaoh.lua
-- Called by Pharaohmon's sequence SQ_BINDCK to see whether it is still bound, that is, held by a bind effect and
-- unable to act. If it is free, SQ_BEND lets the boss take up its usual way of moving again, which shows nothing by
-- itself; if it is still bound, it only goes on standing.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
