-- hit_g_d2dktower.lua
-- Works out the damage when the g_d2dktower object is hit: an ordinary hit takes 50 HP, and below 50 HP its final
-- damage sequence plays. A charged hit plays that sequence at once; techniques do nothing.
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
