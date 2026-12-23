-- mch_e_geko.lua
-- Called by the casting sequence SQ_MAGIC of the enemy e_geko. Counts the castings in g_magicCount; after four, each
-- further attempt puts the enemy back to standing, until a player's hit on a Geko (hit_e_geko.lua) sets the count
-- back to 0.
if not g_magicCount then
    g_magicCount = 0
end
-- The count is one global for the stage, so all copies of e_geko share the four castings.
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
