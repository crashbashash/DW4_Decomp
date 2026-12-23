-- hit_g_d1bkwall.lua
-- When a breakable wall is hit: takes 34 HP, or all it has left if the helper funcTameWazaHitCheck recognises the
-- hit, and plays the damaged or the breaking sequence. Only techniques of kinds 40040 to 40099 (Freeze, Power Down,
-- sleep, bind and the like) do nothing to it; fire, ice, thunder, dark and poison techniques hit like any other blow.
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
