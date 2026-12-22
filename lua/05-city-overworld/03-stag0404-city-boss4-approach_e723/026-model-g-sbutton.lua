-- gene28_32.lua
-- Runs when enemy group 28 or 32 is finished. The first time it only remembers this; when the second group is
-- finished too, floor button 2 gets power.
if g_lFLG03 ~= 1 then
    g_lFLG03 = 1
else
    be:sd("MODELCTRL", "g_sbutton", 2, "SQ_POWERON")
end
