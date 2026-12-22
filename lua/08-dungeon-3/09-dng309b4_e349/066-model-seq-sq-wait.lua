-- mch_e_geko.lua
-- Called by a sequence of the enemy Geko: the first four calls in the stage are only counted, and every later one
-- puts the calling Geko back into its waiting sequence. All Geko share the one counter.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
