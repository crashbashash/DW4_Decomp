-- mch_e_geko.lua
-- Limits how often the enemy Geko casts in a row. Its casting sequence SQ_MAGIC calls this: the first four castings
-- are counted in g_magicCount, any later one is broken off and the Geko only stands. A player's hit on a Geko sets
-- the count back to 0 (hit_e_geko.lua).

-- One count for all Gekos of the stage, not one for each; it lasts until the stage is left.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
