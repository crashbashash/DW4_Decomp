-- hit_g_rock01z02.lua
-- Works out a hit on the rock: techniques such as Freeze, Power Down, sleep and bind, and hits that are not a
-- player's bullet, do nothing. Any other bullet, also of a fire, ice, thunder, dark or poison technique, takes 34 HP,
-- or destroys the rock at once if the helper for 'Tame' attacks recognises it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLTisPlayerBullet() == 0 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-34)
    if be:MDLgetHp() >= 32 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
