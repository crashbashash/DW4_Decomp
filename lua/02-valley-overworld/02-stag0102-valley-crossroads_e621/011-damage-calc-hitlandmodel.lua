-- hit_g_wall02z01.lua
-- Runs when the breakable wall (g_wall02z01) is hit: a normal hit takes 50 HP, a hit that passes the
-- funcTameWazaHitCheck test breaks it at once. When it breaks, its invisible wall is switched off so that players can
-- pass.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:sd("HITLANDMODEL", "hitwall02z01", 0, "OFFHIT")
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:sd("HITLANDMODEL", "hitwall02z01", 0, "OFFHIT")
    be:MDLsetSeq("SQ_DDMG")
end
