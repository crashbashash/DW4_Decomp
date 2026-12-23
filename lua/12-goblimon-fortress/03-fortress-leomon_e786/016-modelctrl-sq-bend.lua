-- bck_e_mecha4.lua
-- Called from the standing and walking sequences of the boss Mecha4 to bring it back to its usual behaviour: unless
-- it is bound, it plays SQ_BEND, in which it takes up its usual way of moving again and stands. The player sees
-- nothing special. While the bind effect lasts, nothing is done.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
