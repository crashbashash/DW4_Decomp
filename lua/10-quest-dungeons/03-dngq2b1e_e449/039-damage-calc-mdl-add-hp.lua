-- hit_g_d2bkwall.lua
-- Runs when a breakable wall is hit: a normal blow takes 34 HP, as do fire, ice, thunder, dark and poison techniques;
-- a hit that passes the helper's 'tame' check takes all that is left. Only techniques such as Freeze, Power Down,
-- sleep and bind do nothing. The wall then plays its damage or its breaking sequence.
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
