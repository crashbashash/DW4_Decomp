-- hit_g_d2bkstone.lua
-- Works out a hit on the breakable stone (g_d2bkstone): only techniques such as Freeze, Power Down, sleep and bind
-- (kinds 40040 to 40099) do nothing. Any other hit, also a fire, ice, thunder, dark or poison technique, takes 20 HP,
-- and one that passes the funcTameWazaHitCheck test destroys it at once.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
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
