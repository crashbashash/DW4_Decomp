-- hit_g_torchz02.lua, hit_g_bbarrelsz02.lua, hit_g_bossymbolz02.lua, hit_g_bush01z02.lua, hit_g_bush02z02.lua,
-- hit_g_woodencasez02.lua
-- Runs when a torch, barrel, boss symbol, bush or wooden case is hit: techniques do nothing, a normal hit takes 50 HP
-- and breaks it once fewer than 50 are left, a charged hit breaks it at once.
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
