-- bck_e_pharaoh.lua
-- Called by Pharaohmon's sequence SQ_BINDCK, which checks whether it is still bound, that is, held in place by a
-- player's bind technique. If it is not, SQ_BEND lets the boss take up its usual way of moving again; if it is, it
-- just stands.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
