-- aof_g_dtrailmon.lua
-- Called by the Trailmon's sequences SQ_B3TRIL01 and SQ_B4TRIL01: ends the effect object x_dtrailmon (copy 0) by
-- playing its last sequence, SQ_DDMG, after which a model vanishes. What the effect looks like, what the Trailmon
-- does in these two sequences and why the effect ends there is not known.
be:sd("MODELCTRL", "x_dtrailmon", 0, "SQ_DDMG", 0)
