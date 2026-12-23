-- bck_e_infermo.lua
-- Called by Infermo's sequence SQ_BINDCK, which checks whether the enemy is still bound. If it is not, SQ_BEND brings
-- it back to its usual behaviour; while it is bound, nothing happens.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
-- BIND is the status of an enemy that a player's binding hit keeps from acting for a time.
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    -- Nothing one sees: the enemy takes up its usual way of moving again and stands.
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
