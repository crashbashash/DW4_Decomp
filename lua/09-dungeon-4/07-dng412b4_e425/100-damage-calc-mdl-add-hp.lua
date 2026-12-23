-- hit_g_d4bkwall.lua
-- Runs when the breakable wall g_d4bkwall is hit. A normal blow, or a technique of fire, ice, thunder, dark or
-- poison, takes 34 HP, a charged blow takes all that is left; the wall shakes off a small hit while HP remains and
-- breaks up when it is used up. Only techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do
-- nothing to it.

-- The wall does not turn towards the one who hit it, as models otherwise do.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- 'Tame' is Japanese for charging: 0 means the hit was not the charged weapon blow.
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- The sequence of breaking up, after which the wall is gone.
        be:MDLsetSeq("SQ_DDMG")
    end
end
