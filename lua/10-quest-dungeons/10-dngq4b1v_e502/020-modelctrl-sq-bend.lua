-- bck_e_pharaoh.lua
-- Called by Pharaohmon's sequence SQ_BINDCK to choose how he goes on. If he is not bound, he plays SQ_BEND, which
-- shows nothing special: he takes up his usual way of moving again and stands. If he is still bound, he only stands
-- in SQ_WAIT.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
