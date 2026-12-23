-- hit_g_d2dktower.lua
-- Runs when the dark tower is hit. Techniques like Freeze, Power Down, sleep or bind do nothing; fire, ice, thunder,
-- dark and poison ones hit like any blow. A normal blow takes 50 HP, a charged blow destroys it at once. Its
-- destruction calls ded_g_d2dktower.lua, which sets flag 137 (dark tower destroyed), so that the tower does not stand
-- there again and enemy group 6 stops coming back.
be:MDLsetDMGTurn(0)
-- A technique of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens. Fire, ice,
-- thunder, dark and poison techniques go on below like any other blow.
if funcTechWazaHitCheck() == 1 then
-- 0: not a charged blow.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- With less than 50 HP left the tower already breaks up (SQ_DDMG); otherwise it only shows a small hit.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    -- Charged blow: breaks up at once, whatever HP it has left.
    be:MDLsetSeq("SQ_DDMG")
end
