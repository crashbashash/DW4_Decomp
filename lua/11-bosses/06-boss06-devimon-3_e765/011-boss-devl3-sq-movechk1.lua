-- matt02.lua
-- When a player enters or leaves this area while Devimon is there, chooses where his sequences SQ_MOVECHK1 and
-- SQ_MOVECHK2 begin: with somebody inside the first at the label stay, with nobody inside both at move. matt01.lua is
-- the counterpart for another area. What each check decides and where the area lies is not known.
if be:MDLisLive("f_devl3", 0) == 1 then
    if be:MATisPlayer() == 1 then
        -- SETLABEL only sets where the sequence begins the next time it plays. The second check is left as it is;
        -- matt01.lua sets it to stay when its own area is empty.
        be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_MOVECHK1/stay")
    else
        be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_MOVECHK1/move")
        be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_MOVECHK2/move")
    end
end
