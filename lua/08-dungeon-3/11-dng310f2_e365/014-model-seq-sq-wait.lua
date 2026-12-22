-- mch_e_geko.lua
-- Called for the enemy Geko: counts its first four calls in g_magicCount, a counter shared by the whole stage, and
-- once that stands at 4 puts the Geko back into its standing sequence instead.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
