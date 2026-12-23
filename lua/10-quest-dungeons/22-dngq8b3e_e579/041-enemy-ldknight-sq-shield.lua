-- wht_e_ldknight.lua
-- Runs when the boss e_ldknight (LordKnightmon) runs into a wall while walking (SQ_WALK): instead of walking on, it
-- plays its shield sequence, SQ_SHIELD. What the shield does is not known from here.
be:sd("MODELCTRL", "e_ldknight", be:MDLgetRamNo(), "SQ_SHIELD")
