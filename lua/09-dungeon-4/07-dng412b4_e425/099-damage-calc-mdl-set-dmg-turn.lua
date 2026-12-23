-- hit_g_box.lua
-- Runs when a box is hit. A blow or a technique of fire, ice, thunder, dark or poison takes 100 HP from it and breaks
-- it at once: SQ_DDMG is the sequence of breaking up, after which the box vanishes. Only techniques such as Freeze,
-- Power Down, sleep and bind (kinds 40040 to 40099) do nothing to it. The box does not turn towards the one who hit
-- it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
