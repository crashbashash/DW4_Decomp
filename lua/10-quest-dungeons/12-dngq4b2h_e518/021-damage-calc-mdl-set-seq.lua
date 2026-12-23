-- hit_g_d2dktower.lua
-- Works out a hit on the tower g_d2dktower: techniques that only leave an effect (Freeze, Power Down, sleep, bind and
-- the like) do nothing; a normal blow, or a fire, ice, thunder, dark or poison technique, takes 50 HP, and a charged
-- attack destroys it at once. With less than 50 HP left it plays its destruction sequence.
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
