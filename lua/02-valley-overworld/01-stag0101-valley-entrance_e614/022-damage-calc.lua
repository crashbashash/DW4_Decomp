-- hit_g_rock01z01.lua
-- Runs when a rock (g_rock01z01) is hit: techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099)
-- do nothing here, and neither does a hit that is not a player's bullet. Other bullets, also fire, ice, thunder, dark
-- and poison techniques, take 34 HP off or break it at once, depending on the check for charged hits
-- (funcTameWazaHitCheck).
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLTisPlayerBullet() == 0 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-34)
    if be:MDLgetHp() >= 32 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
