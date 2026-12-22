-- hit_g_bossymbolz04.lua, hit_g_bush01z04.lua, hit_g_torchz04.lua
-- Works out a hit on a boss symbol, a bush or a torch: techniques do nothing, other hits take 50 HP or, if they pass
-- the 'tame' check, play the heaviest damage sequence (SQ_DDMG) at once. SQ_DDMG also plays when under 50 HP are
-- left.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
