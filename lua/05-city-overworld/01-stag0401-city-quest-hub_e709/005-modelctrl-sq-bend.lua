-- bck_e_infermo.lua
-- Called by the sequence SQ_BINDCK of the enemy Infermo, which checks whether it is still bound. If it is not, it
-- plays SQ_BEND: nothing the player sees, the enemy just takes up its usual way of moving again. While it is bound,
-- nothing happens.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
