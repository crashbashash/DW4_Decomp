-- hit_g_cannon03z03.lua
-- When a g_cannon03z03 cannon is hit, takes 20 HP from it, even if the hit was a technique. Only for other hits does
-- it then play the small-hit sequence, or SQ_DDMG once no HP are left.
be:MDLsetDMGTurn(0)
be:MDLaddHp(-20)
if funcTechWazaHitCheck() == 1 then
elseif be:MDLgetHp() >= 1 then
    be:MDLsetSeq("SQ_SDMG")
else
    be:MDLsetSeq("SQ_DDMG")
end
