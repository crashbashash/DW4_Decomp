-- hit_g_d4bkwall.lua
-- Works out a hit on the breakable wall g_d4bkwall: techniques such as Freeze, Power Down, sleep and bind (kinds
-- 40040 to 40099) do nothing, a charged attack takes all its HP at once, and any other hit, also a fire, ice,
-- thunder, dark or poison technique, takes 34 HP. The wall then plays its small-damage sequence, or SQ_DDMG when no
-- HP is left.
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
