-- hit_g_poison01z03.lua
-- Runs when a player hits a poison device. Techniques like Freeze, Power Down, sleep or bind (kinds 40040 to 40099)
-- do nothing; an ordinary hit, also by a fire, ice, thunder, dark or poison technique, takes 50 HP. A charged blow,
-- or a hit that leaves less than 50 HP, plays its breaking sequence SQ_DDMG and adds 100 HP. Why it gets HP back, and
-- what the device does to the players, is not shown here.
be:MDLsetDMGTurn(0)
-- A technique of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens. Fire, ice,
-- thunder, dark and poison techniques are not ignored.
if funcTechWazaHitCheck() == 1 then
-- Not a charged blow either: an ordinary hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- 50 is also what one ordinary hit takes: with less than that left, the device breaks now and not at the next
    -- hit.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
        -- Added on top of the HP that are left, just after the breaking sequence is started. The reason is not known.
        be:MDLaddHp(100)
    end
-- A charged blow breaks the device at once, whatever HP it has.
else
    be:MDLsetSeq("SQ_DDMG")
    be:MDLaddHp(100)
end
