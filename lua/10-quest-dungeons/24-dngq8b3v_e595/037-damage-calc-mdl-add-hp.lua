-- hit_g_d4bkwall.lua
-- Works out a hit on the dungeon's breakable wall: techniques do nothing, a normal hit takes 34 HP, and a hit that
-- funcTameWazaHitCheck recognises takes all that is left. The wall then plays a small damage sequence, or another one
-- when its HP are used up.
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
