-- bck_e_infermo.lua, bck_e_mecha4.lua
-- Called from a sequence of the enemies Infermo and Mecha 4: lets the enemy go on to its sequence SQ_BEND, unless it
-- has the status BIND.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
