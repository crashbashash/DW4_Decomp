-- hit_g_boxfield.lua
-- Runs when a box in the field (g_boxfield) is hit: any hit that is not caught by the technique check takes 100 HP
-- and breaks it. For box 0 it also closes the i_breakcur sign if that is on the screen.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
    if be:MDLgetRamNo() == 0 and be:MDLisLive("i_breakcur", 0) == 1 then
        be:sd("MODELCTRL", "i_breakcur", 0, "SQ_CLOSE")
    end
end
