-- aim_f_devl1.lua
-- Called by a sequence of Devimon that asks where to go: gives him the stored position of an f_devl1b, the model an
-- e_mecha4bs evolves into. After a fatal hit he changes over to such a model, and so reappears at its place.
-- wf2_f_devl1b.lua stores the position and copy number, called by a sequence of that f_devl1b.
be:MDLsetWorldPosTarget(g_devl1b)
