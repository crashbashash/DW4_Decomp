-- hit_g_bush02z01.lua, hit_g_torchz01.lua, hit_g_woodencasez01.lua, hit_g_bbarrelsz01.lua, hit_g_bossymbolz01.lua,
-- hit_g_bush01z01.lua
-- Runs when a bush, torch, wooden case, barrel or boss symbol is hit. An ordinary hit takes 50 HP and damages or
-- breaks the object, by the HP left; a charged blow breaks it at once. Only techniques such as Freeze, Power Down,
-- sleep and bind do nothing to it; fire, ice, thunder, dark and poison techniques hit like any other blow.
be:MDLsetDMGTurn(0)
-- A technique of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens to the object.
-- Other techniques count as blows.
if funcTechWazaHitCheck() == 1 then
-- Not a charged blow, so an ordinary hit. With less than 50 HP left the object breaks (SQ_DDMG).
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
-- A charged blow breaks it whatever HP it has.
else
    be:MDLsetSeq("SQ_DDMG")
end
