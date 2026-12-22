-- gene37_41.lua
-- Runs when enemy group 37 or 41 is finished. The first time it only remembers this; when the second group is
-- finished too, floor button 3 gets power.
if g_lFLG04 ~= 1 then
    g_lFLG04 = 1
else
    be:sd("MODELCTRL", "g_sbutton", 3, "SQ_POWERON")
end
