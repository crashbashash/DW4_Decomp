-- wht_e_ldknight.lua
-- Called by LordKnightmon's walking sequence SQ_WALK when he runs into a wall (call name 'WHit'): makes this copy of
-- the boss play his shield sequence, SQ_SHIELD. What the shield does in the fight, and why he raises it at a wall, is
-- not known.
be:sd("MODELCTRL", "e_ldknight", be:MDLgetRamNo(), "SQ_SHIELD")
