-- bck_e_infermo.lua, bck_e_mecha4.lua
-- Called by the enemies Infermo (from its sequence SQ_BINDCK) and Mecha 4 (while it stands or walks). Unless the
-- enemy is bound, it plays SQ_BEND: nothing one sees, it only takes up its usual way of moving again. A bound enemy
-- must not move, so it is left as it is.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
