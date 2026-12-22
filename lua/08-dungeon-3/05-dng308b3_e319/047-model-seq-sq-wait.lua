-- mch_e_geko.lua
-- Called by a sequence of the Geko enemy: lets it go on for the first four calls, then puts the enemy back to
-- standing. The count is one global that is never reset here, so all Geko in the stage share it.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
