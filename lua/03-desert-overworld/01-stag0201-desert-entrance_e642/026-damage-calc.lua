-- hit_g_woodencasez02.lua, hit_g_bbarrelsz02.lua, hit_g_bossymbolz02.lua, hit_g_bush01z02.lua, hit_g_bush02z02.lua,
-- hit_g_darktower.lua
-- Runs when a wooden case, barrel, boss symbol, bush or the Dark Tower is hit: techniques such as Freeze, Power Down,
-- sleep and bind do nothing here, a charged blow with the weapon destroys it at once, and any other hit, also a fire,
-- ice, thunder, dark or poison technique, takes 50 HP. It breaks as soon as fewer than 50 HP are left.
be:MDLsetDMGTurn(0)
-- A technique of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens. Other
-- techniques hit like any blow.
if funcTechWazaHitCheck() == 1 then
-- Not the charged blow (kind PCCA, SQ_ATCKTM), so an ordinary hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- With fewer than 50 HP left it breaks now, even if some HP remain. Why it does not wait for 0 is not known.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- SQ_DDMG: it breaks up and vanishes.
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
