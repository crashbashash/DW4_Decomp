-- wht_g_dmovescaffold.lua
-- Called by a sequence of a moving scaffold: starts its movement SQ_MVMI or SQ_MVPL in turn, using the model's HP
-- (100 or 99) as the memory of which one comes next.
if be:MDLgetHp() == 100 then
    be:MDLsetSeq("SQ_MVMI")
    be:MDLaddHp(-1)
else
    be:MDLsetSeq("SQ_MVPL")
    be:MDLaddHp(1)
end
