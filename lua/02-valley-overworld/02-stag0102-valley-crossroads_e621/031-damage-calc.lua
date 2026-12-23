-- hit_g_box.lua, hit_g_bbarrelgz01.lua, hit_g_bbarrelmz01.lua
-- Runs when a box or one of two kinds of barrel is hit: the hit takes 100 HP from it and plays its destruction
-- sequence. Only techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) do nothing here;
-- fire, ice, thunder, dark and poison techniques hit like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
