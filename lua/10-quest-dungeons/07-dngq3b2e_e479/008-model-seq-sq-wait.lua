-- mch_e_geko.lua
-- Called from the magic sequence (SQ_MAGIC) of the enemy Geko, to limit its castings: the first four are only
-- counted, every later one puts the calling Geko back to standing. All Gekos share the count; a player's hit on a
-- Geko (hit_e_geko.lua) sets it back, so that they can cast again.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
