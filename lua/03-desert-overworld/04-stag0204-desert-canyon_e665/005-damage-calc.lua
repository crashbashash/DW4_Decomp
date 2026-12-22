-- hit_g_cannon01.lua
-- Runs when a cannon of type 1 is hit: techniques do nothing, any other hit takes 50 HP. The cannon plays its
-- small-hit sequence while at least 50 HP are left, otherwise its destruction sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
