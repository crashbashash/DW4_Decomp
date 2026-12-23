-- mch_e_geko.lua
-- Called by Geko's casting sequence SQ_MAGIC: counts the castings of all Gekos in the stage together. After four, a
-- Geko that wants to cast only stands, until a player's hit on any Geko sets the counter g_magicCount back to 0
-- (hit_e_geko.lua). Why the limit is four is not known.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
