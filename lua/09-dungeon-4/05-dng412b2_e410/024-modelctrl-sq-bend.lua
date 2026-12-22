-- bck_e_mecha4.lua, bck_e_infermo.lua
-- When a sequence of the enemy Mecha4 or Infermo calls it, makes that enemy play the sequence SQ_BEND, unless it has
-- the status BIND at that moment.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
