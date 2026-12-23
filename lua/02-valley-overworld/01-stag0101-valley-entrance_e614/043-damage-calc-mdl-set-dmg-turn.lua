-- hit_g_boxfield.lua
-- Runs when a box (g_boxfield) is hit: any hit takes 100 HP and plays its breaking sequence, except techniques such
-- as Freeze, Power Down, sleep or bind (kinds 40040 to 40099), which do nothing here. Fire, ice, thunder, dark and
-- poison techniques hit like any other blow. For box 0 it also closes the i_breakcur sign on the screen, if that is
-- there.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
    if be:MDLgetRamNo() == 0 and be:MDLisLive("i_breakcur", 8) == 1 then
        be:sd("MODELCTRL", "i_breakcur", 8, "SQ_CLOSE")
    end
end
