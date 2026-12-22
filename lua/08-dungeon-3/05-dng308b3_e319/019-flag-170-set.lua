-- ded_g_d3bkwall.lua
-- Runs when the breakable wall g_d3bkwall is destroyed: sets flag 170, so that the wall is not put up again at the
-- stage's next start, and makes g_dcap object 0 play its destruction sequence.
be:FLGset(170, 1)
be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG")
