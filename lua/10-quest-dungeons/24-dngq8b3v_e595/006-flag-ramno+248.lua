-- ded_g_dscrap.lua
-- Runs when a g_dscrap object, scrap that only thunder destroys (a player's thunder technique too, but not kinds
-- 40040 to 40099 or enemies' attacks), breaks up in its sequence SQ_DDMG. Sets the flag of that copy: 248 plus its
-- number, counted from 0. start.lua asks for flags 248 and 249 and places two scraps, so 250 and 251, flags of the
-- boss fights with e_ldknight, are never reached from here.
be:FLGset(be:MDLgetRamNo() + 248, 1)
