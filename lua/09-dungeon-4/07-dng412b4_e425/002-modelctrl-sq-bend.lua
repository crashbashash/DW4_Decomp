-- bck_e_infermo.lua
-- Called by the sequence SQ_BINDCK of the enemy e_infermo, which checks whether it is still bound. If it no longer
-- has the status BIND, it plays SQ_BEND, which shows nothing but lets it stand and move in its usual way again; while
-- bound, nothing happens.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
