-- hit_g_bossymbolz03.lua
-- When a boss symbol is hit, ignores techniques and takes 50 HP for an ordinary hit. It plays SQ_DDMG if under 50 HP
-- are left, or at once if funcTameWazaHitCheck reports its kind of hit; otherwise the small-hit sequence.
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
