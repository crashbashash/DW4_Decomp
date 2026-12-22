-- mch_e_geko.lua
-- Called by a sequence of the enemy Geko: counts the first four calls in a counter shared by the whole stage, and
-- from the fifth call on puts the calling Geko back into its waiting sequence.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
