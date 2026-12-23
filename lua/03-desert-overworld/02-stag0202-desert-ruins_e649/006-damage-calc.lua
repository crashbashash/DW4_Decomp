-- hit_g_cannon01.lua
-- Works out a hit on the cannon: only techniques such as Freeze, Power Down, sleep and bind do nothing. Any other
-- hit, also a fire, ice, thunder, dark or poison technique, takes 50 HP. The cannon shows a small hit while at least
-- 50 HP are left, otherwise its destruction.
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
