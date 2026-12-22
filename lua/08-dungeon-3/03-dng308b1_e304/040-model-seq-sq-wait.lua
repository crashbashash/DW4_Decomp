-- mch_e_geko.lua
-- Counts its calls by the enemy e_geko in one counter for the whole stage; the first four only raise the count, and
-- every later call puts the calling model back into its waiting sequence.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
