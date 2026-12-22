-- hit_g_boxfield.lua
-- Runs when a box (g_boxfield) is hit: any hit that is not a technique takes 100 HP and plays its breaking sequence.
-- For box 0 it also closes the i_breakcur sign on the screen, if that is there.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
    if be:MDLgetRamNo() == 0 and be:MDLisLive("i_breakcur", 8) == 1 then
        be:sd("MODELCTRL", "i_breakcur", 8, "SQ_CLOSE")
    end
end
