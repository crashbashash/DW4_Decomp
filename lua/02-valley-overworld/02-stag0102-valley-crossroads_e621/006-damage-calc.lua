-- hit_g_rock01z01.lua
-- Runs when a small rock (g_rock01z01) is hit: a player's normal hit takes 34 HP and shakes or breaks it, a charged
-- hit breaks it at once. Techniques get no further handling here, and hits that are not a player's do nothing.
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
