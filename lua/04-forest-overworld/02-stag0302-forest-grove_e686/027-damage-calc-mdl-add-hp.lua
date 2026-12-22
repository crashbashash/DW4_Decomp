-- hit_g_poison01z03.lua
-- Runs when the g_poison01z03 object is hit: a normal hit takes 50 HP, a charged one triggers SQ_DDMG at once, and
-- techniques do nothing. Whenever SQ_DDMG plays, 100 HP are added back.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
        be:MDLaddHp(100)
    end
else
    be:MDLsetSeq("SQ_DDMG")
    be:MDLaddHp(100)
end
