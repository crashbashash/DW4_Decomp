-- mch_e_geko.lua
-- Called by the sequence SQ_MAGIC of the enemy Geko each time it casts. Counts the castings; after four it is sent
-- back to standing instead, until a hit on a Geko sets the count back (hit_e_geko.lua). All Gekos of the stage share
-- the one count.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
