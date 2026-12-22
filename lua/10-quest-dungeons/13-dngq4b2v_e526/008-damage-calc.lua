-- hit_g_d2bkwall.lua
-- Works out the damage when the wall g_d2bkwall is hit: techniques do nothing, a hit that passes funcTameWazaHitCheck
-- takes all its HP, any other hit takes 34. Then plays the small-hit sequence, or SQ_DDMG when no HP is left.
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
