-- bck_e_tonogeko.lua
-- Called by the boss Tonogeko's own standing and walking sequences (SQ_WAIT, SQ_WALK); bck_ means 'back to which
-- sequence'. Unless he is bound (status BIND, he cannot act), it plays SQ_BEND: nothing one sees, he takes up his
-- usual way of moving (AIMAP) again and stands. A bound boss so gets it back only when the bind is over. Why it is
-- done at every stand or walk is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
