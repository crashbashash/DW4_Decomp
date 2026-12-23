-- bck_e_mammos.lua
-- Called from the boss Mammos's standing sequence SQ_WAIT: sends him on to his sequence SQ_SWON, unless he is bound
-- (status BIND, left by a player's bind technique), in which case he stays as he is. The prefix bck_ marks scripts
-- that choose which sequence a model goes back to. What SQ_SWON looks like for Mammos, and so why he goes there from
-- standing, is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_SWON")
end
