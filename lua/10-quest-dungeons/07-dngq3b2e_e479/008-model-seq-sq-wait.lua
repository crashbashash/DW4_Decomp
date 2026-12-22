-- mch_e_geko.lua
-- Called from a sequence of the enemy Geko: the first four calls in the stage are only counted, and every later one
-- puts the calling Geko back to standing. The count is shared by all of them.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
