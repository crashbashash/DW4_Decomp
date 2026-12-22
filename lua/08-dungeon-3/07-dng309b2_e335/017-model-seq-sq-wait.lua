-- mch_e_geko.lua
-- Called by a sequence of the enemy e_geko: counts the calls in g_magicCount up to four, and from then on puts the
-- calling enemy back into its standing sequence instead.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
