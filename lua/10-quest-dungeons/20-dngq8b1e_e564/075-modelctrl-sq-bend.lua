-- bck_e_infermo.lua, bck_e_mecha4.lua
-- Called from the sequences of two enemies (SQ_BINDCK of e_infermo, SQ_WAIT and SQ_WALK of e_mecha4): unless the
-- enemy is bound, meaning held by the technique bind, it plays SQ_BEND. That shows nothing special; the enemy stands
-- and takes up its usual way of moving again.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
