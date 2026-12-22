-- matf01.lua
-- When all players stand in the area while flag 49 is off, makes the lightning object appear and switches it on half
-- a second later; happens once per visit to the stage.
if be:MATisAllPlayer() == 1 and be:FLGisOn(49) == 0 and g_IFLG05 ~= 1 then
    be:sd("MODELCTRL", "g_lightningz02", 0, "GENERATE", "V<320,110,-140>/V<0,0,0>", 5)
    be:sd("MODELCTRL", "g_lightningz02", 0, "SQ_SWON", 35)
    g_IFLG05 = 1
else
end
