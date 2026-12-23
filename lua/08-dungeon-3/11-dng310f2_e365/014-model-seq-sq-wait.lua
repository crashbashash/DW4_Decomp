-- mch_e_geko.lua
-- Called by the casting sequence SQ_MAGIC of the enemy Geko. Counts the castings in g_magicCount, which all Gekos of
-- the stage share; after four, a Geko that tries to cast is put back to standing, until a player's hit on a Geko sets
-- the count back.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
