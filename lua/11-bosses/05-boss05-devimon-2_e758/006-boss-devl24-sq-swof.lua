-- bht_f_devl24.lua
-- Called by the sequence SQ_WALK of the Devimon part f_devl24 when its blow touches somebody: one frame later both
-- copies of the part are switched off, whichever of them hit. chk_x_041fblst01a.lua can switch them on again, once
-- per appearance. The variables g_arm and g_DRILLchk hint at arms with drills; what the parts look like and why both
-- stop is not known.
be:sd("MODELCTRL", "f_devl24", 0, "SQ_SWOF", 1)
be:sd("MODELCTRL", "f_devl24", 1, "SQ_SWOF", 1)
