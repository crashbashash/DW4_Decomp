-- hit_g_d2bkwall.lua
-- Works out a hit on a breakable wall: techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the
-- like) do nothing, a charged attack breaks it at once, and any other hit, also by fire, ice, thunder, dark and
-- poison techniques, takes 34 HP. Plays the matching damage or breaking sequence.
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
