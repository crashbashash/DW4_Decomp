-- gene45.lua
-- Runs when enemy group 45, the Dark Tower's, is finished: destroys the tower and sets flag 498, so that it does not
-- appear again when the stage is next entered.
if be:FLGisOn(498) == 0 then
    be:sd("MODELCTRL", "g_darktower", 0, "SQ_DDMG")
    be:FLGset(498, 1)
end
