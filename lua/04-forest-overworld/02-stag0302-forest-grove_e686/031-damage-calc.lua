-- hit_g_woodencasez03.lua, hit_g_bush02z03.lua, hit_g_chakraz03.lua, hit_g_torchz03.lua, hit_g_bossymbolz03.lua,
-- hit_g_bush01z03.lua
-- Runs when a wooden case, bush, torch, chakra object or boss symbol is hit: a normal hit takes 50 HP and plays a hit
-- sequence, a charged one plays SQ_DDMG at once. Only techniques such as Freeze, Power Down, sleep and bind (kinds
-- 40040 to 40099) do nothing; fire, ice, thunder, dark and poison techniques hit like any other blow.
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
