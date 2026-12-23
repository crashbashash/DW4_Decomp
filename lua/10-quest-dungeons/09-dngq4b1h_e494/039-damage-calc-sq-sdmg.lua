-- hit_g_d2bkstone.lua
-- When a player hits the breakable stone (g_d2bkstone), an ordinary hit, also a fire, ice, thunder, dark or poison
-- technique, takes 20 HP; the charged blow with the weapon breaks it at once. Only techniques like Freeze, Power
-- Down, sleep and bind do nothing. The stone then plays its small-hit or breaking sequence. ded_g_d2bkstone.lua sets
-- flag 115 when it is destroyed, so that it is not placed again.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks for the charged blow (hit kind 20000, TAME is charging). It takes all the HP that is
    -- left.
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-20)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
