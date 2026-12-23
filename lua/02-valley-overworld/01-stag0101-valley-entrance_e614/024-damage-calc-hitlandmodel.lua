-- hit_g_wall01z01.lua
-- Runs when the breakable wall is hit: techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099)
-- do nothing here; other hits, also fire, ice, thunder, dark and poison techniques, take 50 HP off or break it at
-- once. When it breaks, the invisible wall behind it is switched off so that players can pass.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:sd("HITLANDMODEL", "hitwall01z01", 0, "OFFHIT")
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:sd("HITLANDMODEL", "hitwall01z01", 0, "OFFHIT")
    be:MDLsetSeq("SQ_DDMG")
end
