-- hit_g_bush02z01.lua, hit_g_torchz01.lua, hit_g_woodencasez01.lua, hit_g_bbarrelsz01.lua, hit_g_bossymbolz01.lua,
-- hit_g_bush01z01.lua
-- Runs when a bush, torch, wooden case, barrel or boss symbol is hit: an ordinary hit takes 50 HP and plays the
-- damage sequence for the HP left, while a hit that funcTameWazaHitCheck recognises plays the last one (SQ_DDMG) at
-- once.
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
