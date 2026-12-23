-- hit_g_cannon01.lua
-- When a g_cannon01 cannon is hit, takes 50 HP from it, then plays its small-hit sequence, or SQ_DDMG if fewer than
-- 50 HP are left. Only techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do nothing; fire,
-- ice, thunder, dark and poison techniques hit like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
