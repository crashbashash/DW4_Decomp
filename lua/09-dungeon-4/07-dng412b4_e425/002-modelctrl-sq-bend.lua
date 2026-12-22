-- bck_e_infermo.lua
-- Called by a sequence of the enemy e_infermo; makes that same enemy play its sequence SQ_BEND, unless it has the
-- status BIND.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
