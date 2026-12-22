-- hit_g_box.lua, hit_g_bbarrelgz01.lua, hit_g_bbarrelmz01.lua
-- Runs when a box or one of two kinds of barrel is hit: any hit that is not a technique takes 100 HP from it and
-- plays its destruction sequence; techniques do nothing here.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
