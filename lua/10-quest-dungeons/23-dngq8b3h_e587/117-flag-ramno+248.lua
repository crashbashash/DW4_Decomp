-- ded_g_dscrap.lua
-- Called when a g_dscrap object is destroyed (sequence SQ_DDMG), which only a thunder hit does. Sets the flag of that
-- copy, 248 for copy 0 and 249 for copy 1; start.lua puts the object out only while its flag is off, so it does not
-- stand there again. What the object looks like, and why only thunder destroys it, is not known.
be:FLGset(be:MDLgetRamNo() + 248, 1)
