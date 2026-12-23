-- bck_e_tonogeko.lua
-- Called by Tonogekomon's standing and walking sequences (SQ_WAIT, SQ_WALK). Unless the technique bind is holding it,
-- it plays SQ_BEND: nothing one sees, the boss just takes up its usual way of moving again (AIMAP) and stands. So it
-- can move on once a bind is over; what else may have changed its way of moving is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
-- While it is still bound nothing is done; the check comes again when one of the two sequences calls the script next.
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
