-- mch_e_geko.lua
-- Called by a sequence of the enemy e_geko: the first four calls are only counted, and every later one puts the enemy
-- back into its standing sequence. The count is one global shared by all copies of the enemy.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
