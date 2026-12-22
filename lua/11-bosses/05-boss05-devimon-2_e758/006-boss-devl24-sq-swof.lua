-- bht_f_devl24.lua
-- Runs when a blow of the Devimon part f_devl24 lands: switches both copies of that part off one frame later.
be:sd("MODELCTRL", "f_devl24", 0, "SQ_SWOF", 1)
be:sd("MODELCTRL", "f_devl24", 1, "SQ_SWOF", 1)
