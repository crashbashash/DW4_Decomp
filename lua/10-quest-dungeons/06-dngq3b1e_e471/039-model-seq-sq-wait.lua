-- mch_e_geko.lua
-- Called by the enemy Geko's casting sequence SQ_MAGIC; counts the castings. After four, a Geko that tries to cast
-- only goes back to standing, until a player's hit on a Geko sets the count back (hit_e_geko.lua). All Gekos of the
-- stage share the one counter.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
