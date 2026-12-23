-- hit_g_dcellwall.lua
-- Works out a hit on the wall g_dcellwall, which only fire destroys: a hit of the fire element breaks it at once, any
-- other hit only shakes it, and techniques like Freeze, Power Down, sleep or bind do nothing. No HP are counted. When
-- it breaks, ded_g_dcellwall.lua sets flag 247, so that start.lua does not place it again.
be:MDLsetDMGTurn(0)
-- Only techniques of the kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) do nothing; fire, ice,
-- thunder, dark and poison ones go on below like any other blow.
if funcTechWazaHitCheck() == 1 then
-- BLPgetAttackZokusei gives the element of an enemy's attack, so it is an enemy's fire that is asked for here, not a
-- player's.
elseif be:BLPgetAttackZokusei() == "fire" then
    -- SQ_DDMG: the wall breaks and vanishes, whatever HP it has.
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
