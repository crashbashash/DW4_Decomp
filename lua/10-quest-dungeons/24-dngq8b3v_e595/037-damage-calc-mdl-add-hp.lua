-- hit_g_d4bkwall.lua
-- Works out a hit on the dungeon's breakable wall: Freeze, Power Down, sleep, bind and the like do nothing, any other
-- hit, also a fire, ice, thunder, dark or poison technique, takes 34 HP, and a charged blow with the weapon takes all
-- that is left. The wall then plays a small damage sequence, or SQ_DDMG, in which it breaks up, when its HP are used
-- up.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks for the charged blow (PCCA, sequence SQ_ATCKTM): it breaks the wall at once.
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
