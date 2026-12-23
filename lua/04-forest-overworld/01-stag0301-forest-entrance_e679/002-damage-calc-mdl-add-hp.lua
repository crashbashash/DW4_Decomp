-- hit_g_poison01z03.lua
-- Runs when the object g_poison01z03 is hit; five of them stand in the forest entrance. Only techniques such as
-- Freeze, Power Down, sleep and bind do nothing; a normal hit, also by a fire or ice technique, takes 50 HP and
-- breaks it when fewer than 50 are left, and a charged blow breaks it at once. What the object looks like, and
-- whether it poisons anybody, is not shown by the scripts.

-- The object does not turn towards the player who hit it.
be:MDLsetDMGTurn(0)
-- Only kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) end here without any effect; fire, ice,
-- thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
-- funcTameWazaHitCheck asks whether the hit was a charged blow; 0 means it was not.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- Asked after the 50 HP are taken: with 50 or more left it only plays the small wound.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
        -- Adds HP although the object is just breaking up; what this is for is not known.
        be:MDLaddHp(100)
    end
else
    -- A charged blow: it breaks up at once, however many HP it has left.
    be:MDLsetSeq("SQ_DDMG")
    be:MDLaddHp(100)
end
