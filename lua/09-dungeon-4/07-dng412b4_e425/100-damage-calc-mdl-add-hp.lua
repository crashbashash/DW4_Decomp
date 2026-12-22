-- hit_g_d4bkwall.lua
-- When the dungeon 4 wall g_d4bkwall is hit, takes 34 HP from it, or all its HP if funcTameWazaHitCheck recognises
-- the attack. Plays one sequence while HP is left and another when it is used up; techniques do nothing.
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
