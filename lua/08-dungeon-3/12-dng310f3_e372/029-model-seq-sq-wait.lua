-- mch_e_geko.lua
-- Called by the magic sequence SQ_MAGIC of the enemy Geko. Counts the castings; after four, a Geko that tries to cast
-- goes back to standing instead. All Gekos of the stage share the count, and a player's hit on a Geko
-- (hit_e_geko.lua) sets it back.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
