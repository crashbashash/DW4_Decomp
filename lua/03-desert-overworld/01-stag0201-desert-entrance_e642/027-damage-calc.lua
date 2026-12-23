-- hit_g_cannon01.lua
-- Works out a hit on the cannon: techniques such as Freeze, Power Down, sleep and bind do nothing here, any other
-- hit, also a fire, ice, thunder, dark or poison technique, takes 50 HP. With less than 50 HP left it plays its
-- destruction, otherwise a small hit.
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
