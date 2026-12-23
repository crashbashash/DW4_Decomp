-- hit_g_d3bkwall.lua
-- Runs when a player hits a breakable wall (g_d3bkwall). Techniques such as Freeze, Power Down, sleep and bind do
-- nothing, a charged blow breaks it at once, and any other hit, also a fire, ice, thunder, dark or poison technique,
-- takes 34 HP. When no HP are left the wall breaks up, and its ded_ script sets flag 135 (wall 0) or 136 (wall 1) so
-- that it stays gone.

-- The wall does not turn towards the player who hits it, as a model otherwise would.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- Asks whether the hit was a charged blow; if not, it counts as an ordinary one.
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- The wall breaks up and vanishes.
        be:MDLsetSeq("SQ_DDMG")
    end
end
