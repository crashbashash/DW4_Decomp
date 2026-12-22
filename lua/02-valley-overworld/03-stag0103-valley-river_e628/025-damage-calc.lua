-- hit_g_numepodz01.lua
-- Runs when a Nume pod is hit: a technique does nothing, a hit that funcTameWazaHitCheck recognises destroys it at
-- once, and any other hit takes 50 HP and destroys it when fewer than 50 are left.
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
