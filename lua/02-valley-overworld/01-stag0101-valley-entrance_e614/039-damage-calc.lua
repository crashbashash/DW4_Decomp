-- hit_g_rock02z01.lua
-- Runs when a rock (g_rock02z01) is hit: techniques and anything that is not a player's attack do nothing. A hit that
-- passes the funcTameWazaHitCheck test breaks it at once; any other takes 20 HP until it breaks.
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
