-- gene46_50.lua
-- Runs when enemy group 46 or 50 is finished. The first time it only remembers this; when the second group is
-- finished too, floor button 4 gets power.
if g_lFLG05 ~= 1 then
    g_lFLG05 = 1
else
    be:sd("MODELCTRL", "g_sbutton", 4, "SQ_POWERON")
end
