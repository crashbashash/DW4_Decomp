-- gene10_14.lua
-- Runs when enemy group 10 or 14 is finished. The first time it only remembers this; when the second group is
-- finished too, floor button 0 gets power.
if g_lFLG01 ~= 1 then
    g_lFLG01 = 1
else
    be:sd("MODELCTRL", "g_sbutton", 0, "SQ_POWERON")
end
