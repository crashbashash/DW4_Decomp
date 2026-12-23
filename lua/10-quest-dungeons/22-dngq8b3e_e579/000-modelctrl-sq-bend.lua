-- bck_e_mecha4.lua, bck_e_infermo.lua
-- Called by the sequences SQ_WAIT and SQ_WALK of the enemy e_mecha4 and SQ_BINDCK of e_infermo: unless the enemy is
-- bound (status BIND, it cannot act), it plays SQ_BEND. The player sees nothing of that: the enemy takes up its usual
-- way of moving again and stands. A bound one is left as it is.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
