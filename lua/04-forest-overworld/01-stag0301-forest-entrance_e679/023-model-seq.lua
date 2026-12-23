-- mch_e_geko.lua
-- Called by the sequence SQ_MAGIC of the enemy Geko each time it casts: lets four castings through, then makes it
-- stand and wait instead. A hit on a Geko (hit_e_geko.lua) sets the count back to 0. The count g_magicCount is one
-- for all Gekos of the stage together.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
