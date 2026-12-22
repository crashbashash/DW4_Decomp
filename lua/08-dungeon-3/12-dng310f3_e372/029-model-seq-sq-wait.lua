-- mch_e_geko.lua
-- Called by a sequence of the Geko enemy: counts the first four calls, and from the fifth on puts the calling Geko
-- back into its waiting sequence. The count is shared by all Gekos and is not reset here.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
