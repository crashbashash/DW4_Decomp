-- hit_g_d4bkwall.lua
-- Works out the damage when a player hits one of the breakable walls: techniques do nothing, a charged blow destroys
-- it at once, and any other hit takes 34 HP. Then plays the wall's damage or destruction sequence.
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
