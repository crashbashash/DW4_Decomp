-- bck_e_infermo.lua, bck_e_mecha4.lua
-- Called by a sequence of the enemies Infermo (SQ_BINDCK) and Mecha4 (SQ_WAIT, SQ_WALK): plays SQ_BEND, by which the
-- enemy takes up its usual way of moving again. An enemy that is still bound, that is held in place by the technique
-- bind, is left as it is.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
