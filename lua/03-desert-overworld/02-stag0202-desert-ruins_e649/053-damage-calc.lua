-- hit_g_rock02z02.lua
-- When a g_rock02z02 rock is hit: techniques and anything not fired by a player do nothing, a normal hit takes 20 HP
-- until the rock is destroyed, and a hit that passes funcTameWazaHitCheck destroys it at once.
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
