-- bck_e_pharaoh.lua
-- Called from Pharaohmon's sequence SQ_BINDCK, which checks whether it is still bound. If it is not, SQ_BEND lets it
-- take up its usual way of moving again; if it is, it only goes back to standing, because a bound enemy cannot act.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
