-- bht_x_015factn06a.lua
-- Called by the attack sequences SQ_ATCKa and SQ_ATCKb of the effect or bullet x_015factn06a when it touches
-- somebody, a wall or the floor: it then plays its sequence SQ_BREK. SkullGreymon's script bck_e_skulgrey.lua lets
-- him stand still while copies 0 and 1 of it are there. What it looks like, who fires it and what SQ_BREK does beyond
-- that is not known.
be:MDLsetSeq("SQ_BREK")
