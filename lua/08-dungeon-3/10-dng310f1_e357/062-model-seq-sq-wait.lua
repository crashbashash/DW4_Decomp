-- mch_e_geko.lua
-- Called by a sequence of the enemy Geko: the first four calls are only counted, in a global variable; every later
-- call puts the Geko back into its standing sequence. The count is not reset here.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
