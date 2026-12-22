-- matt11.lua
-- Switches moving scaffolds 0 to 2 on when a player enters the area, and puts them back to waiting when nobody is in
-- it any more.
if be:MATisPlayer() == 1 then
    if g_dmovescaffold ~= 1 then
        be:sd("MODELCTRL", "g_dmovescaffold", 0, "SQ_SWON")
        be:sd("MODELCTRL", "g_dmovescaffold", 1, "SQ_SWON")
        be:sd("MODELCTRL", "g_dmovescaffold", 2, "SQ_SWON")
        g_dmovescaffold = 1
    end
else
    be:sd("MODELCTRL", "g_dmovescaffold", 0, "SQ_WAIT")
    be:sd("MODELCTRL", "g_dmovescaffold", 1, "SQ_WAIT")
    be:sd("MODELCTRL", "g_dmovescaffold", 2, "SQ_WAIT")
    g_dmovescaffold = 0
end
