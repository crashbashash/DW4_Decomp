-- hit_g_woodencasez05.lua
-- Runs when a wooden case is hit. Techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like)
-- do nothing. Any other blow, also a fire, ice, thunder, dark or poison technique, takes 50 HP and the case shakes
-- or, with less than 50 HP left, breaks; a hit that passes the charged-attack check (funcTameWazaHitCheck) breaks it
-- at once.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
