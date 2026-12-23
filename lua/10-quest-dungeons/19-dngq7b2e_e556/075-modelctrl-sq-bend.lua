-- bck_e_tonogeko.lua
-- Called again and again while the boss Tonogeko stands or walks (SQ_WAIT, SQ_WALK). Unless a player's bind technique
-- holds him, it plays SQ_BEND, which gives him back his usual way of moving (AIMAP) and lets him stand; the player
-- sees nothing of it. While he is bound it does nothing, so that he does not move again too early. Why it is repeated
-- even when he was never bound is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
