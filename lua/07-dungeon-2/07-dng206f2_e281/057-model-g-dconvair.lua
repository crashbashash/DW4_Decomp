-- matt01.lua
-- Switches the g_dconvair device on when a player enters the area, and puts it back to waiting when nobody is in it
-- any more.
if be:MATisPlayer() == 1 then
    if g_dconvair01 ~= 1 then
        be:sd("MODELCTRL", "g_dconvair", 0, "SQ_SWON")
        g_dconvair01 = 1
    end
else
    be:sd("MODELCTRL", "g_dconvair", 0, "SQ_WAIT")
    g_dconvair01 = 0
end
