-- hit_g_d2dktower.lua
-- Runs when the dark tower (g_d2dktower) is hit. An ordinary blow takes 50 HP and breaks it once fewer than 50 are
-- left, a charged blow breaks it at once. Techniques like Freeze, Power Down, sleep and bind do nothing; fire, ice,
-- thunder, dark and poison ones hit like any blow. When it breaks, ded_g_d2dktower.lua sets flag 137, which stops
-- enemy groups 4, 9 and 10 from sending more enemies.

-- The tower does not turn towards the one who hit it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
-- 0: not a charged blow, so an ordinary one.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- A rest of less than one blow counts as broken, so the HP need not reach 0.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
