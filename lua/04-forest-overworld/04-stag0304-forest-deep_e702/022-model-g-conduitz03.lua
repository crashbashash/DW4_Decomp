-- matf07.lua, matf08.lua
-- Switches the six g_conduitz03 conduits on when a player is in the area, three with one sequence and three with
-- another, and all off when nobody is. Runs whenever a player enters or leaves either of the two areas that share it.
-- What the conduits are for, and where the two areas lie, is not known.
if be:MATisPlayer() == 1 then
    -- Conduits 0 to 2 play SQ_SWON01, conduits 3 to 5 SQ_SWON02. Both switch on; how they differ, and why three and
    -- three, is not known.
    be:sd("MODELCTRL", "g_conduitz03", 0, "SQ_SWON01")
    be:sd("MODELCTRL", "g_conduitz03", 1, "SQ_SWON01")
    be:sd("MODELCTRL", "g_conduitz03", 2, "SQ_SWON01")
    be:sd("MODELCTRL", "g_conduitz03", 3, "SQ_SWON02")
    be:sd("MODELCTRL", "g_conduitz03", 4, "SQ_SWON02")
    be:sd("MODELCTRL", "g_conduitz03", 5, "SQ_SWON02")
-- Nobody is left in this area: all six go off. The other area that shares the script is not asked.
else
    be:sd("MODELCTRL", "g_conduitz03", 0, "SQ_SWOF")
    be:sd("MODELCTRL", "g_conduitz03", 1, "SQ_SWOF")
    be:sd("MODELCTRL", "g_conduitz03", 2, "SQ_SWOF")
    be:sd("MODELCTRL", "g_conduitz03", 3, "SQ_SWOF")
    be:sd("MODELCTRL", "g_conduitz03", 4, "SQ_SWOF")
    be:sd("MODELCTRL", "g_conduitz03", 5, "SQ_SWOF")
end
