-- hit_g_boxfield.lua
-- Runs when a field box (g_boxfield) is hit: any hit that is not a technique takes 100 HP and breaks it. The first
-- time, while flag 514 is off, it also makes the g_tcounter00 object appear and sets the flag, so that this happens
-- only once.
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
