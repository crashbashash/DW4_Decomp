-- mch_e_geko.lua
-- Called by a sequence of the enemy Geko: counts up to four calls in g_magicCount, and from then on makes Geko stand
-- and wait instead. A hit on Geko sets the count back to 0.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
