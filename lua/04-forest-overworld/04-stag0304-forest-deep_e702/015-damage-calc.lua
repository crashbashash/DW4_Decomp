-- hit_g_bossymbolz03.lua
-- Runs when a player hits one of the boss symbols set up with the stage. Techniques like Freeze, Power Down, sleep or
-- bind (kinds 40040 to 40099) do nothing; an ordinary hit, also by a fire, ice, thunder, dark or poison technique,
-- takes 50 HP. A charged blow, or a hit that leaves less than 50 HP, plays the breaking sequence SQ_DDMG. No flag is
-- set and no other script is called; what the symbols are for is not known.
be:MDLsetDMGTurn(0)
-- A technique of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens. Fire, ice,
-- thunder, dark and poison techniques are not ignored.
if funcTechWazaHitCheck() == 1 then
-- Not a charged blow either: an ordinary hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- 50 is also what one ordinary hit takes: with less than that left, the symbol breaks now and not at the next
    -- hit.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
-- A charged blow breaks the symbol at once, whatever HP it has.
else
    be:MDLsetSeq("SQ_DDMG")
end
