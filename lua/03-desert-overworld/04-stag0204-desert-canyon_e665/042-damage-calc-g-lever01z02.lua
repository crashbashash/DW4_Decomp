-- hit_g_wall01z02.lua
-- Works out a hit on the breakable wall: techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099)
-- do nothing; fire, ice, thunder, dark and poison techniques hit like any other blow. A normal blow takes 50 HP and a
-- charged one breaks it at once. When it breaks, the way is free and the lever behind it appears.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
        be:sd("HITLANDMODEL", "hitwall01z02", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_lever01z02", 0, "GENERATE", "V<155,60,440>/V<0,90,0>", 5)
    end
else
    be:MDLsetSeq("SQ_DDMG")
    be:sd("HITLANDMODEL", "hitwall01z02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_lever01z02", 0, "GENERATE", "V<155,60,440>/V<0,90,0>", 5)
end
