-- hit_g_d1bkwall.lua
-- Runs when a player hits the breakable wall g_d1bkwall. An ordinary hit, also by a fire, ice, thunder, dark or
-- poison technique, takes 34 HP; a charged blow with the weapon takes all that is left; Freeze, Power Down, sleep,
-- bind and the like do nothing. With no HP left the wall breaks; ded_g_d1bkwall.lua then removes the g_dcap objects
-- with it and sets flag 129, so that the wall is not put up again.
be:MDLsetDMGTurn(0)
-- Only techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) leave the wall unharmed.
-- Fire, ice, thunder, dark and poison ones hit like any blow.
if funcTechWazaHitCheck() == 1 then
else
    -- Asks for the charged blow (kind PCCA, sequence SQ_ATCKTM), which breaks the wall at once.
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
