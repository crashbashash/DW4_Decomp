-- wht_g_dmovescaffold.lua
-- Keeps a moving scaffold going to and fro: called from its sequence SQ_SWON when it runs into a wall, it starts the
-- movements SQ_MVMI and SQ_MVPL in turn. The scaffolds are switched on by matt11.lua and matt12.lua when a player
-- comes near.

-- The HP only serve as a memory: 100 means SQ_MVMI comes next, 99 means SQ_MVPL. Which way each one goes is not shown
-- here.
if be:MDLgetHp() == 100 then
    be:MDLsetSeq("SQ_MVMI")
    be:MDLaddHp(-1)
else
    be:MDLsetSeq("SQ_MVPL")
    be:MDLaddHp(1)
end
