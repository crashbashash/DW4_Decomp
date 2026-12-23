-- matt09.lua
-- Runs when a player enters or leaves the area. Once nobody is left in it, puts floor button 0 (g_dbutton1), the only
-- one in the stage, into its working state again with SQ_POWERON. The button is a trap: when it is switched on,
-- hit_g_dbutton1.lua makes it play SQ_SWHIT, a hit box around it. It lies in front of door 5 but has nothing to do
-- with it: matt02.lua opens that door as soon as a player enters its area.
if be:MATisPlayer() ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
end
