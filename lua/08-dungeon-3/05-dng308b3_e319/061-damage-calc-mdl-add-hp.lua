-- hit_g_d3bkwall.lua
-- Works out a hit on the breakable wall of dungeon 3: techniques like Freeze, Power Down, sleep and bind do nothing.
-- An ordinary blow, or a fire, ice, thunder, dark or poison technique, takes 34 HP; a charged blow with the weapon
-- takes all the HP left. While HP remain the wall plays its small-hit sequence, otherwise it breaks up, and
-- ded_g_d3bkwall.lua sets flag 170 (wall destroyed).
be:MDLsetDMGTurn(0)
-- A technique of the kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens. Fire, ice,
-- thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks whether it was the charged blow (kind PCCA, sequence SQ_ATCKTM).
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        -- The charged blow breaks the wall at once, however many HP it still has.
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
