-- hit_g_atcksabtnz02.lua
-- When a g_atcksabtnz02 object is hit: techniques do nothing, a normal hit takes 50 HP, and a hit that passes
-- funcTameWazaHitCheck knocks it out at once. Each knock-out gives it 100 HP back.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
        be:MDLaddHp(100)
    end
else
    be:MDLsetSeq("SQ_DDMG")
    be:MDLaddHp(100)
end
