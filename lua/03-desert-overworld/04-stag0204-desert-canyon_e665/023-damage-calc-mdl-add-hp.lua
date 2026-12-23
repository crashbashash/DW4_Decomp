-- hit_g_atcksabtnz02.lua
-- Runs when an attack cactus is hit: techniques like Freeze, Power Down, sleep or bind (kinds 40040 to 40099) do
-- nothing. Any other normal hit, also a fire, ice, thunder, dark or poison technique, takes 50 HP; a charged one
-- brings it down at once. When it goes down it gets 100 HP back; the script does not show why, nor whether the cactus
-- stands up again.
be:MDLsetDMGTurn(0)
-- A technique of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens. Fire, ice,
-- thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
-- Not the charged blow, so a normal hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- It goes down as soon as fewer than 50 HP are left, less than one more normal hit takes. Why the limit is not 0
    -- is not known.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
        -- HP are added although it has just gone down, so it is not left at 0. What becomes of it is decided by its
        -- sequence SQ_DDMG, not here.
        be:MDLaddHp(100)
    end
-- The charged blow: down at once, whatever HP it has.
else
    be:MDLsetSeq("SQ_DDMG")
    be:MDLaddHp(100)
end
