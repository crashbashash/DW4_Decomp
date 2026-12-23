-- hit_g_d4bkwall.lua
-- Works out a hit on the breakable wall g_d4bkwall: techniques that only leave a status (Freeze, Power Down, sleep,
-- bind and the like) do nothing. Any other hit, also a fire, ice, thunder, dark or poison technique, takes 34 HP, and
-- a charged attack takes all it has left. Then it plays the sequence for a damaged or a destroyed wall.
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
