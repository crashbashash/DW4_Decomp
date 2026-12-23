-- hit_g_dtbkwall.lua
-- Works out a hit on the breakable wall: techniques that only leave an effect (Freeze, Power Down, sleep, bind and
-- the like) do nothing. A normal hit, also a fire, ice, thunder, dark or poison technique, takes 34 HP, and a charged
-- attack (funcTameWazaHitCheck) breaks it at once. It then plays the sequence for a damaged or a destroyed wall.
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
