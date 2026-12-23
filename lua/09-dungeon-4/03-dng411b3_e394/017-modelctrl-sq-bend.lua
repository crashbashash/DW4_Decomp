-- bck_e_infermo.lua
-- Called by the sequence SQ_BINDCK of the enemy e_infermo, which checks whether it is still bound. If this copy no
-- longer has the status BIND, which keeps it from acting, it plays SQ_BEND and so goes back to its usual behaviour;
-- while it is bound, nothing happens.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
