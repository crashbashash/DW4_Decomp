-- hit_g_d2dktower.lua
-- When the dark tower is hit: a technique does nothing. A hit that funcTameWazaHitCheck recognises plays SQ_DDMG at
-- once; any other takes 50 HP and plays a small hit, or SQ_DDMG when less than 50 HP is left.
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
