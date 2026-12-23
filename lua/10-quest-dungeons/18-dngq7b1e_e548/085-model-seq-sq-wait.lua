-- mch_e_geko.lua
-- Limits the castings of the enemy e_geko: called by its casting sequence SQ_MAGIC. The first four castings are only
-- counted in g_magicCount; after that each call puts it back into standing (SQ_WAIT), until a player's hit on a Geko
-- (hit_e_geko.lua) sets the count to 0. All copies of the enemy share the one count.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
