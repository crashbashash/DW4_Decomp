-- matt01.lua
-- When a player enters or leaves this area while Devimon is there, chooses where his sequences SQ_MOVECHK1 and
-- SQ_MOVECHK2 begin: with somebody inside both at the label move, with nobody inside the second at stay. matt02.lua
-- does the reverse for another area. What each check decides and where the area lies is not known.
if be:MDLisLive("f_devl3", 0) == 1 then
    if be:MATisPlayer() == 1 then
        -- SETLABEL only sets where the sequence begins the next time it plays; it does not start it.
        be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_MOVECHK2/move")
        be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_MOVECHK1/move")
    else
        -- Only the second check is set back. The first is set to stay by matt02.lua, when somebody is in that
        -- script's area.
        be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_MOVECHK2/stay")
    end
end
