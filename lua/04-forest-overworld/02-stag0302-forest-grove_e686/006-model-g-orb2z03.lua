-- syc_g_orbz03.lua
-- Keeps the second orb in step with the first: as the first orb's sequence reaches each of its four stages, the
-- second one is told to play the matching sequence.
if be:MDLisCallName("st1") == 1 then
    be:sd("MODELCTRL", "g_orb2z03", 0, "SQ_T020")
elseif be:MDLisCallName("st2") == 1 then
    be:sd("MODELCTRL", "g_orb2z03", 0, "SQ_T040")
elseif be:MDLisCallName("st3") == 1 then
    be:sd("MODELCTRL", "g_orb2z03", 0, "SQ_T060")
elseif be:MDLisCallName("st4") == 1 then
    be:sd("MODELCTRL", "g_orb2z03", 0, "SQ_T080")
end
