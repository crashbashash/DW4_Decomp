-- matt02.lua
-- When a player enters or leaves this area while Devimon is there, switches his movement checks: with somebody inside
-- the first is set to stay, with nobody inside both are set to move.
if be:MDLisLive("f_devl3", 0) == 1 then
    if be:MATisPlayer() == 1 then
        be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_MOVECHK1/stay")
    else
        be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_MOVECHK1/move")
        be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_MOVECHK2/move")
    end
end
