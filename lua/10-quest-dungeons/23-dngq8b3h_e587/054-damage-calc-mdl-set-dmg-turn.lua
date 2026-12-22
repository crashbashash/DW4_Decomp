-- hit_g_box.lua
-- Runs when a box is hit: any hit that is not a technique takes 100 HP from it and plays its damage sequence SQ_DDMG.
-- Techniques do nothing to it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
