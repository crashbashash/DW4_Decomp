-- wht_e_ldknight.lua
-- Makes the enemy 'ldknight' that called it play its shield sequence. Runs when a sequence of that enemy calls it.
be:sd("MODELCTRL", "e_ldknight", be:MDLgetRamNo(), "SQ_SHIELD")
