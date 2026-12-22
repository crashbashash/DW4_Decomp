-- hit_g_woodencasez02.lua, hit_g_bbarrelsz02.lua, hit_g_bossymbolz02.lua, hit_g_bush01z02.lua, hit_g_bush02z02.lua,
-- hit_g_darktower.lua
-- Works out a hit on a wooden case, barrel, boss symbol, bush or the dark tower: a technique does nothing here, an
-- ordinary hit takes 50 HP, and a hit that funcTameWazaHitCheck recognises destroys it at once.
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
