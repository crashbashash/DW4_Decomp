-- hit_g_d1bkwall.lua
-- When a breakable wall (g_d1bkwall) is hit, takes 34 HP from it, or all its HP if the hit was a charged blow, and
-- plays the damage or the breaking sequence. Only techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind
-- and the like) do nothing to it; fire, ice, thunder, dark and poison ones hit like any other blow. The breaking
-- sequence calls ded_g_d1bkwall.lua, which opens up the room behind.
be:MDLsetDMGTurn(0)
-- A technique of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): no effect on the wall. Fire,
-- ice, thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
else
    -- 0: not a charged blow. The wall's full HP, and so how many blows of 34 it takes, is not known from here.
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        -- A charged blow breaks the wall at once.
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
