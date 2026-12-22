-- hit_g_bossymbolz04.lua
-- Runs when the g_bossymbolz04 object is hit. Techniques do nothing; a hit that passes the funcTameWazaHitCheck test
-- destroys it at once, any other takes 50 HP and destroys it when fewer than 50 are left.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
