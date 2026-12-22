-- wht_e_ldknight.lua
-- Called by a sequence of the enemy e_ldknight: makes that same copy of the enemy play its shield sequence.
be:sd("MODELCTRL", "e_ldknight", be:MDLgetRamNo(), "SQ_SHIELD")
