-- matt09.lua
-- When no player is left in the area, powers button 0 (g_dbutton1) up again, as start.lua does at the beginning.
-- Hitting that button opens nothing: hit_g_dbutton1.lua only plays its hit sequence. Door 5, on the same line as the
-- button, is opened by the area of matt02.lua. Why the button is powered again only when the area is empty is not
-- known.
if be:MATisPlayer() ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
end
