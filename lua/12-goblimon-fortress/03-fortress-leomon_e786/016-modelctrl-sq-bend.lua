-- bck_e_mecha4.lua
-- Called by a sequence of the enemy Mecha4: makes that same Mecha4 play the sequence SQ_BEND, unless it is still
-- under the bind effect.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
