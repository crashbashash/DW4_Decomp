-- mch_e_geko.lua
-- Called by the sequence SQ_MAGIC of the enemy Geko, when it casts: counts the castings, and once four are counted
-- makes the calling Geko only stand. All Gekos share the count; any player's hit on a Geko sets it back to 0
-- (hit_e_geko.lua), and they can cast again.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
