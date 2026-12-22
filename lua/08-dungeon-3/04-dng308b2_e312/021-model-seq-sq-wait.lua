-- mch_e_geko.lua
-- Called by a sequence of the enemy Geko: counts the calls and, after the first four, sends the model back to
-- standing. The counter is one global for the whole stage and is never reset here.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
