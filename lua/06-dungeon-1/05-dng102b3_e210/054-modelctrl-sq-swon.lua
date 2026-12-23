-- bck_e_mammos.lua
-- Called by the waiting sequence (SQ_WAIT) of the boss Mammos to choose what it goes back to: unless it is bound, it
-- plays SQ_SWON. While it is bound nothing is sent, so it stays in its waiting sequence. What SQ_SWON does for this
-- boss is not known; other bosses play SQ_BEND here, which takes up their usual way of moving again.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_SWON")
end
