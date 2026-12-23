-- mch_e_geko.lua
-- Called by the sequence SQ_MAGIC of the enemy e_geko each time it casts. All copies of e_geko in the stage share the
-- count g_magicCount: after four castings, each further attempt sends the caster back to standing, until a hit on an
-- e_geko sets the count back (hit_e_geko.lua).
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
