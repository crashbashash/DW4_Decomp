-- syc_g_orbz03.lua
-- Keeps the second orb in step with the first, which is the timer of the fight at the Stone Circle and fills with red
-- as time runs out. The first orb's sequence SQ_SWON, started by mate00.lua, calls this at four stages, and the
-- second orb then plays the matching sequence. Why there are two orb models is not known.
if be:MDLisCallName("st1") == 1 then
    -- T020, T040, T060 and T080 are the four stages of the timer in order. What exactly each one shows is not known
    -- from the scripts.
    be:sd("MODELCTRL", "g_orb2z03", 0, "SQ_T020")
elseif be:MDLisCallName("st2") == 1 then
    be:sd("MODELCTRL", "g_orb2z03", 0, "SQ_T040")
elseif be:MDLisCallName("st3") == 1 then
    be:sd("MODELCTRL", "g_orb2z03", 0, "SQ_T060")
elseif be:MDLisCallName("st4") == 1 then
    be:sd("MODELCTRL", "g_orb2z03", 0, "SQ_T080")
end
