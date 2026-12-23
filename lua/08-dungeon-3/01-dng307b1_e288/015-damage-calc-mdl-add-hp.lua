-- hit_g_d3bkwall.lua
-- Runs when the breakable wall is hit. Only techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to
-- 40099) do nothing; fire, ice, thunder, dark and poison techniques hit like any other blow. An ordinary hit takes 34
-- HP, and a hit that funcTameWazaHitCheck recognises takes all that is left. The wall then plays its damage or
-- destruction sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
