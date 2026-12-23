-- mch_e_geko.lua
-- Called by the enemy Geko's casting sequence SQ_MAGIC and counts the castings: four are let through, after that Geko
-- is sent back to standing. A player's hit on a Geko sets the count back, so that it can cast again. The counter is
-- one global shared by all Gekos of the stage.
if not g_magicCount then
    g_magicCount = 0
end
if g_magicCount < 4 then
    g_magicCount = g_magicCount + 1
else
    be:MDLsetSeq("SQ_WAIT")
end
