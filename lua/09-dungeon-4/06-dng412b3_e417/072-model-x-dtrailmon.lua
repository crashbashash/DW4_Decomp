-- aof_g_dtrailmon.lua
-- Called by a sequence of the Trailmon model: makes the Trailmon effect object (x_dtrailmon, copy 0) play its
-- sequence SQ_DDMG.
be:sd("MODELCTRL", "x_dtrailmon", 0, "SQ_DDMG", 0)
