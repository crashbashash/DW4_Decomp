-- gene55_59.lua
-- Runs when enemy group 55 or 59 is finished. The first time it only remembers this; when the second group is
-- finished too, floor button 5 gets power.
if g_lFLG06 ~= 1 then
    g_lFLG06 = 1
else
    be:sd("MODELCTRL", "g_sbutton", 5, "SQ_POWERON")
end
