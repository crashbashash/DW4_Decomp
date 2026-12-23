-- mch_e_geko.lua
-- Called by the casting sequence SQ_MAGIC of the enemy e_geko: lets four castings through and from the fifth on makes
-- it only stand, until a player's hit on a Geko sets the count back (hit_e_geko.lua). All Gekos of the stage share
-- the one count.

-- A global of the stage's scripts, not one per model: every Geko's casting adds to the same count.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    -- Four castings are used up: break off SQ_MAGIC and stand.
    be:MDLsetSeq("SQ_WAIT")
end
