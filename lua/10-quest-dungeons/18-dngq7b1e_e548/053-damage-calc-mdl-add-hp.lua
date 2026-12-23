-- hit_g_d3bkwall.lua
-- Works out a hit on the g_d3bkwall wall: techniques such as Freeze, Power Down, sleep or bind (kinds 40040 to 40099)
-- do nothing. Any other hit, also a fire, ice, thunder, dark or poison technique, takes 34 HP, and one that passes
-- funcTameWazaHitCheck takes all that is left. Plays the small-hit sequence, or SQ_DDMG once no HP remain.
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
