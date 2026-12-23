-- aof_g_dtrailmon.lua
-- Called by the movement sequences of the Trailmon model, SQ_B3TRIL01 and SQ_B4TRIL01: ends the effect model
-- x_dtrailmon, copy 0, by making it play SQ_DDMG, the sequence after which a model vanishes. What the effect looks
-- like, and why it ends at this point of the movement, is not known.
be:sd("MODELCTRL", "x_dtrailmon", 0, "SQ_DDMG", 0)
