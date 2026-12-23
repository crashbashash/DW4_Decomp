-- bck_e_mecha4.lua, bck_e_infermo.lua
-- Called by sequences of the enemies e_mecha4 (standing and walking) and Infermo (SQ_BINDCK, its bind check). Unless
-- the enemy is bound, it plays SQ_BEND, which shows nothing by itself: the enemy takes up its usual way of moving
-- again. While BIND lasts it must stay held, so nothing happens.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
