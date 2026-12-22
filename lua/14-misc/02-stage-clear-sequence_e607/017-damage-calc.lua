-- hit_g_rock01z01.lua
-- Runs when a rock of the first kind (g_rock01z01) is hit: a player's ordinary hit takes 34 HP and plays a small hit
-- or, below 32 HP left, the break; a hit that funcTameWazaHitCheck recognises breaks it at once.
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
