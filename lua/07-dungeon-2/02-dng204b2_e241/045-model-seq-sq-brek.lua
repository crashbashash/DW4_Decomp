-- bht_x_015factn06a.lua
-- Called from the flying sequences SQ_ATCKa and SQ_ATCKb of x_015factn06a, a bullet or effect, when it touches
-- somebody, a wall or the floor: it then plays its sequence SQ_BREK. No damage is worked out here; a hit on a player
-- is handled by the players' hit_ scripts. SkullGreymon's bck_ script lets him wait while both copies are still
-- there. What the object and SQ_BREK look like is not known.
be:MDLsetSeq("SQ_BREK")
