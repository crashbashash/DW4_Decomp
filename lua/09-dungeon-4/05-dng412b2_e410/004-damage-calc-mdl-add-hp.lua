-- hit_g_d4bkwall.lua
-- When the breakable wall is hit, works out the damage: techniques do nothing, a charged ('tame') attack takes all
-- its HP, any other hit takes 34. Then plays the small-hit sequence, or the final one when no HP is left.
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
