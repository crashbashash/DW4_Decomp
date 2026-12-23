-- hit_g_dtbkwall.lua
-- Works out a hit on the breakable wall: techniques that only leave an effect (Freeze, Power Down, sleep, bind and
-- the like) do nothing. Any other hit, fire, ice, thunder, dark and poison techniques included, takes 34 HP, and a
-- charged attack takes all it has left. Then plays the wall's damage sequence, or its breaking one at 0 HP.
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
