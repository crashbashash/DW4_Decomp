-- hit_g_d2bkstone.lua
-- When a player hits the breakable stone (g_d2bkstone), techniques do nothing; an ordinary hit takes 20 HP, and one
-- that funcTameWazaHitCheck recognises takes all that is left. The stone then plays its small-hit sequence, or the
-- one for 0 HP.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-20)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
