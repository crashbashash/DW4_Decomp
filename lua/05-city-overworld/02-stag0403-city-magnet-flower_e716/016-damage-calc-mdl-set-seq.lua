-- hit_g_bossymbolz04.lua, hit_g_bush01z04.lua, hit_g_torchz04.lua
-- Works out a hit on a boss symbol, a bush or a torch. Only techniques like Freeze, Power Down, sleep and bind (kinds
-- 40040 to 40099) do nothing; fire, ice, thunder, dark and poison ones hit like any other blow. A charged blow breaks
-- it at once (SQ_DDMG); any other hit takes 50 HP and breaks it when fewer than 50 HP are left afterwards, otherwise
-- it only shows a small hit.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
-- 'Tame' is Japanese for charging: the check asks whether the hit was the charged blow (kind 20000).
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- Tested after the 50 HP are taken, so it already breaks with 1 to 49 HP left, not only at 0.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
