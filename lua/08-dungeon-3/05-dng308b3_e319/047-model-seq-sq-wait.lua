-- mch_e_geko.lua
-- Called by the casting sequence SQ_MAGIC of the enemy Geko: lets four castings go on, then makes it only stand,
-- until a player's hit on a Geko sets the count back (hit_e_geko.lua). The count g_magicCount is one global, so all
-- Geko of the stage share it. Why it is four is not known.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
