-- mch_e_geko.lua
-- Called by a sequence of the enemy e_geko: counts the first four calls and from the fifth on sends the enemy back to
-- its standing sequence. The counter is never reset here and is shared by all copies of the enemy.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
