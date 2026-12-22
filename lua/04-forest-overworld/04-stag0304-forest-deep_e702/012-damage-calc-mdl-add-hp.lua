-- hit_g_poison01z03.lua
-- When a poison device is hit, ignores techniques and takes 50 HP for an ordinary hit. If under 50 HP are left, or
-- funcTameWazaHitCheck reports its kind of hit, it plays SQ_DDMG and gets 100 HP back.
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
