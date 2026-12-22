-- hit_g_rock02z01.lua
-- Runs when a rock of the second kind (g_rock02z01) is hit: a player's normal hit takes 20 HP and shakes or breaks
-- it, a hit that passes the funcTameWazaHitCheck test breaks it at once. Hits that are not a player's do nothing.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLTisPlayerBullet() == 0 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-20)
    if be:MDLgetHp() >= 20 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
