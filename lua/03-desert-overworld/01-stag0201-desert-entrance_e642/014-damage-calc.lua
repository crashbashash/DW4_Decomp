-- hit_g_rock01z02.lua
-- Runs when a rock is hit: an ordinary player hit takes 34 HP and breaks it once fewer than 32 are left, a charged
-- hit breaks it at once. Techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) and hits that
-- are not a player's do nothing; fire, ice, thunder, dark and poison techniques hit like any other blow.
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
