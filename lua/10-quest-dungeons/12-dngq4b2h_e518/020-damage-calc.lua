-- hit_g_d2bkwall.lua
-- Works out a hit on a breakable wall: techniques that only leave an effect (Freeze, Power Down, sleep, bind and the
-- like) do nothing; a normal blow, or a fire, ice, thunder, dark or poison technique, takes 34 HP, and a charged
-- attack takes all its HP at once. Then plays the wall's damage or destruction sequence.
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
