-- wht_e_ldknight.lua
-- Called by the walking sequence SQ_WALK of the boss e_ldknight (LordKnightmon) when it runs into a wall: it stops
-- walking and plays its shield sequence SQ_SHIELD. What the shield does is not shown here.
be:sd("MODELCTRL", "e_ldknight", be:MDLgetRamNo(), "SQ_SHIELD")
