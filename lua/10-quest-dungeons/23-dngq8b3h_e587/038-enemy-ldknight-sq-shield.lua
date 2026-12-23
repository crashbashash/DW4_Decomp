-- wht_e_ldknight.lua
-- Runs when the boss LordKnightmon (e_ldknight) runs into a wall while walking (SQ_WALK): that copy stops walking and
-- plays SQ_SHIELD, by its name a shield sequence. What the shield does in the fight, and why a wall leads to it, is
-- not known.
be:sd("MODELCTRL", "e_ldknight", be:MDLgetRamNo(), "SQ_SHIELD")
