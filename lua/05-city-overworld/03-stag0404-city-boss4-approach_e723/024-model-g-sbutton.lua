-- gene19_23.lua
-- Runs when enemy group 19 or 23 is finished. The first time it only remembers this; when the second group is
-- finished too, floor button 1 gets power.
if g_lFLG02 ~= 1 then
    g_lFLG02 = 1
else
    be:sd("MODELCTRL", "g_sbutton", 1, "SQ_POWERON")
end
