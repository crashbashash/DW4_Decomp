-- hit_g_d4bkwall.lua
-- Works out a hit on the breakable wall g_d4bkwall. Only techniques of kinds 40040 to 40099 (Freeze, Power Down,
-- sleep, bind and the like) do nothing; fire, ice, thunder, dark and poison techniques hit like any other blow. An
-- ordinary hit takes 34 HP, and a hit that funcTameWazaHitCheck recognises takes all that is left. At 0 HP the wall
-- plays its destruction.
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
