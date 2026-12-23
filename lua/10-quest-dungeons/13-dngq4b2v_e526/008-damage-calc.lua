-- hit_g_d2bkwall.lua
-- Runs when one of the breakable walls g_d2bkwall is hit. Techniques such as Freeze, Power Down, sleep and bind
-- (kinds 40040 to 40099) do nothing, a charged blow breaks it at once, any other hit, also a fire, ice, thunder, dark
-- or poison technique, takes 34 HP. When it breaks, ded_g_d2bkwall.lua sets that wall's flag, so that it stays gone
-- on a later visit.

-- The wall does not turn towards the player who hit it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks for the charged blow (kind 20000).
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
