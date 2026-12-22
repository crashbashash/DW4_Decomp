-- hit_g_d2dktower.lua
-- Works out a hit on the tower g_d2dktower: techniques do nothing, and a normal blow takes 50 HP and destroys it once
-- fewer than 50 are left. A hit that passes the funcTameWazaHitCheck test destroys it at once.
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
