-- hit_g_boxfield.lua
-- Runs when a box of the practice stage's Charge Attack lesson is hit: any hit breaks it, except techniques such as
-- Freeze, Power Down, sleep and bind. The first broken box also makes g_tcounter00 appear, the object whose end
-- closes this lesson (ded_g_tcounter00.lua). Flag 514 means that it has already appeared; first.lua clears it when
-- the stage begins.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
    if be:FLGisOn(514) == 0 then
        be:sd("MODELCTRL", "g_tcounter00", 0, "GENERATE")
        be:FLGset(514, 1)
    else
    end
end
