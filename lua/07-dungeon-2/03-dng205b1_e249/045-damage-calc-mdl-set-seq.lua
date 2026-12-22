-- hit_g_d2dktower.lua
-- Works out the damage when a tower (g_d2dktower) is hit: techniques do nothing, an ordinary hit takes 50 HP, and a
-- hit that funcTameWazaHitCheck recognises brings it down at once.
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
