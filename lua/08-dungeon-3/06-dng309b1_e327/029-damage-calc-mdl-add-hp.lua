-- hit_g_d3bkwall.lua
-- Runs when the breakable wall g_d3bkwall is hit. Techniques like Freeze, Power Down, sleep and bind do nothing; any
-- other hit, also by fire, ice, thunder, dark or poison techniques, takes 34 HP, and a charged blow destroys it at
-- once. When it breaks, ded_g_d3bkwall.lua sets flag 126, which keeps the wall from standing there again, and removes
-- the g_dcap objects.

-- The wall does not turn towards the player who hit it, as models otherwise do.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks whether the hit was a charged blow (kind 20000).
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    -- SQ_SDMG is the reaction of a wall that still stands, SQ_DDMG its breaking up.
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
