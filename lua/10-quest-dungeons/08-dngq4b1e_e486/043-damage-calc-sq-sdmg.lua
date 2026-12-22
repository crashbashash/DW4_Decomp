-- hit_g_d2bkstone.lua
-- Works out the damage when the breakable stone g_d2bkstone is hit: techniques do nothing, a normal hit takes 20 HP,
-- and a hit that funcTameWazaHitCheck recognises takes all its HP at once. Then plays the sequence for a small hit or
-- for no HP left.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-20)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
