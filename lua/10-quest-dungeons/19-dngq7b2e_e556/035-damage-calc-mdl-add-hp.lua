-- hit_g_d3bkwall.lua
-- Works out a hit on a g_d3bkwall wall: techniques do nothing, a normal hit takes 34 HP, and one recognised by
-- funcTameWazaHitCheck takes all that is left. Plays SQ_SDMG while HP remain, otherwise SQ_DDMG.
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
