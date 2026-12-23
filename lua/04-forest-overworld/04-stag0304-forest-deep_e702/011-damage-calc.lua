-- hit_g_cannon03z03.lua
-- When a g_cannon03z03 cannon is hit, takes 20 HP from it, then plays the small-hit sequence, or SQ_DDMG (breaking
-- up) once no HP are left. Techniques like Freeze, Power Down, sleep or bind (kinds 40040 to 40099) take the HP too
-- but play neither, so a cannon they bring to 0 HP stays until the next other hit; fire, ice and the like count as
-- other hits. What tells this cannon apart from the stage's others is not known.
be:MDLsetDMGTurn(0)
be:MDLaddHp(-20)
-- A technique like Freeze, Power Down, sleep or bind (40040 to 40099): the HP are already taken, but no reaction is
-- played, not even at 0 HP. Why is not known.
if funcTechWazaHitCheck() == 1 then
elseif be:MDLgetHp() >= 1 then
    be:MDLsetSeq("SQ_SDMG")
else
    be:MDLsetSeq("SQ_DDMG")
end
