-- bck_e_mecha4.lua, bck_e_infermo.lua
-- Called from sequences of the enemies Mecha4 (when it stands or walks) and Infermo (its check for being bound).
-- Unless the enemy is bound, it goes back to its usual way of moving through the sequence SQ_BEND. So an enemy whose
-- binding has ended begins to move again.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
-- BIND is the status of being bound, for example by a player's bind technique: the enemy cannot act and must stay so.
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    -- Nothing one sees: the enemy takes up its usual way of moving again and stands.
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
