-- hit_g_d3bkwall.lua
-- Works out a hit on the breakable wall of dungeon 3: techniques do nothing, an ordinary blow takes 34 HP, and a hit
-- that funcTameWazaHitCheck recognises takes all the HP it has left. Plays the small-hit sequence, or another one
-- when no HP remain.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
