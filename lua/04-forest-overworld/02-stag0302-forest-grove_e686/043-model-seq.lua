-- mch_e_geko.lua
-- Limits how often a Geko enemy goes on with a sequence: the first four calls are only counted, every later one puts
-- the calling model back to standing. The count is a global of the stage and is never reset here.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
