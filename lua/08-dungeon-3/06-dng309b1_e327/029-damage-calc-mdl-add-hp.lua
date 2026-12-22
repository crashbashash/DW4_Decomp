-- hit_g_d3bkwall.lua
-- Runs when the breakable wall g_d3bkwall is hit: techniques do nothing, an ordinary hit takes 34 HP, and a hit that
-- funcTameWazaHitCheck recognises takes all its HP at once. Plays one sequence while HP is left and another when none
-- is.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
