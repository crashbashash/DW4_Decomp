-- hit_g_barrelshotz01.lua, hit_g_woodencasez01.lua, hit_g_torchz01.lua, hit_g_bbarrelsz01.lua,
-- hit_g_bossymbolz01.lua, hit_g_bush01z01.lua
-- Runs when a breakable object such as a barrel, wooden case, torch, boss symbol or bush is hit: a normal hit takes
-- 50 HP and shakes or breaks it, a hit that passes the funcTameWazaHitCheck test breaks it at once.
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
