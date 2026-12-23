-- hit_g_trapblockz05.lua
-- Runs when the trap block is hit. Techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do
-- nothing; any other hit, also a fire, ice, thunder, dark or poison technique, takes 100 HP, breaks the block and
-- makes enemy groups 46, 50, 53, 56 and 61 begin anew, the same groups that the block's trap script starts.

-- The block does not turn towards the one who hit it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
    -- RESTART begins a group anew even if it is already finished; START, as in the trap script, does nothing with a
    -- finished group.
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-46")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-50")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-53")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-56")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-61")
end
