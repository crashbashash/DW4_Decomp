-- bck_e_pharaoh.lua
-- Called by Pharaohmon's sequence SQ_BINDCK to choose how the boss goes on. If it is not bound, SQ_BEND lets it take
-- up its usual way of moving again; while it still has the status BIND it only stands (SQ_WAIT).
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
