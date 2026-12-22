-- hit_g_poison01z03.lua
-- Works out a hit on a poison object: techniques do nothing, a normal hit takes 50 HP, and a hit that
-- funcTameWazaHitCheck recognises finishes it at once. When it is finished it gets 100 HP back.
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
