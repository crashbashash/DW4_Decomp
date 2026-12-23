-- mch_e_geko.lua
-- Called by Geko's sequence SQ_MAGIC each time it casts: counts the first four castings, and from the fifth on makes
-- Geko stand instead. It does not stop for good: any hit by a player on a Geko sets the count back to 0
-- (hit_e_geko.lua).

-- Not set until the first casting or hit of this visit. All Geko of the stage share this one count.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
