-- hit_g_rock02z01.lua
-- Runs when the rock is hit; only players' bullets and techniques count. An ordinary bullet takes 20 HP and plays the
-- damage sequence for the HP left, one that funcTameWazaHitCheck recognises plays the last one (SQ_DDMG) at once.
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
