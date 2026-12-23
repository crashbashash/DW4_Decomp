-- mch_e_geko.lua
-- Called by the sequence SQ_MAGIC of the enemy Geko, to limit its casting: the first four castings are counted, and
-- after that a Geko that tries to cast only stands. All Geko of the stage share the one counter g_magicCount; a hit
-- on a Geko (hit_e_geko.lua) sets it back.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
