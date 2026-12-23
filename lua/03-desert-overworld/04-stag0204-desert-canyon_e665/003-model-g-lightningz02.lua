-- matf01.lua
-- When all players stand in the area while story flag 49 is off, makes the lightning object appear and switches it on
-- half a second later, once per visit to the stage. With flag 49 on, the start script places four cannons around this
-- same spot instead. No script of this stage sets flag 49; what it records, and what the lightning is for (barrier,
-- hazard or mere show), is not known.

-- g_IFLG05 is this visit's switch for 'the lightning has already appeared'; it is forgotten when the stage is left.
if be:MATisAllPlayer() == 1 and be:FLGisOn(49) == 0 and g_IFLG05 ~= 1 then
    -- Appears after 5 frames and is switched on after 35. No invisible wall is changed along with it.
    be:sd("MODELCTRL", "g_lightningz02", 0, "GENERATE", "V<320,110,-140>/V<0,0,0>", 5)
    be:sd("MODELCTRL", "g_lightningz02", 0, "SQ_SWON", 35)
    g_IFLG05 = 1
else
end
