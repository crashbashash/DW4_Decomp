-- bck_e_infermo.lua, bck_e_mecha4.lua
-- Called by a sequence of the enemies e_infermo and e_mecha4: makes that copy of the enemy play the sequence SQ_BEND,
-- unless it has the status BIND.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
