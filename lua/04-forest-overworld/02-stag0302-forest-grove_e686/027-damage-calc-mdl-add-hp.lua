-- hit_g_poison01z03.lua
-- Runs when the stage object g_poison01z03 is hit. A normal hit, also by a fire, ice, thunder, dark or poison
-- technique, takes 50 HP and plays its small-hit sequence or, with less than 50 HP left, the one in which it breaks
-- up (SQ_DDMG); a charged blow breaks it at once. Only techniques like Freeze, Power Down, sleep and bind do nothing.
-- What it looks like and does to the players is not known from the scripts.
be:MDLsetDMGTurn(0)
-- A technique of the kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): no effect. Other techniques
-- hit like any blow.
if funcTechWazaHitCheck() == 1 then
-- Not a charged blow, so a normal hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- The HP left after this hit: with 50 or more it only plays the small-hit sequence, with less it breaks up now.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
        -- It gets 100 HP back while it breaks up; the reason is not known.
        be:MDLaddHp(100)
    end
else
    -- A charged blow: it breaks at once, however many HP it has.
    be:MDLsetSeq("SQ_DDMG")
    be:MDLaddHp(100)
end
