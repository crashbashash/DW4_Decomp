-- hit_g_d2bkstone.lua
-- Works out the damage when the breakable stone g_d2bkstone is hit: a charged blow with the weapon breaks it at once,
-- any other blow takes 20 HP, also fire, ice, thunder, dark and poison techniques. Only techniques of kinds 40040 to
-- 40099 (Freeze, Power Down, sleep, bind and the like) do nothing. When it breaks, ded_g_d2bkstone.lua sets flag 115,
-- so that the stone is not there again on a later entry.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks whether the hit was the charged blow (kind 20000).
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-20)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    -- HP left: the stone only shows a small hit. None left: it breaks up and vanishes.
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
