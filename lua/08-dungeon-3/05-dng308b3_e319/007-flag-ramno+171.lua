-- ded_g_dcellwall.lua
-- Called by the breaking sequence of a g_dcellwall, a wall that only a hit with the fire element destroys. Sets a
-- flag of its own for each copy, 171 plus the copy's number counted from 0, to record that this wall is broken. The
-- stage's start script uses such flags to deal with walls broken earlier.
be:FLGset(be:MDLgetRamNo() + 171, 1)
