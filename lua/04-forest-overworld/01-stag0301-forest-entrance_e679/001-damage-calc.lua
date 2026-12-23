-- hit_g_woodencasez03.lua, hit_g_bossymbolz03.lua, hit_g_bush01z03.lua, hit_g_bush02z03.lua, hit_g_chakraz03.lua
-- Works out a hit on a wooden case, boss symbol, bush or chakra object: only techniques such as Freeze, Power Down,
-- sleep and bind do nothing. A normal hit, also by a fire, ice, thunder, dark or poison technique, takes 50 HP and
-- breaks it when fewer than 50 are left, and a hit that funcTameWazaHitCheck recognises breaks it at once.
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
