-- bck_e_pharaoh.lua
-- Called by Pharaohmon's sequence SQ_BINDCK, which checks whether it is still bound. If not, SQ_BEND makes it take up
-- its usual way of moving again; while it is bound it only stands, as it cannot act.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
