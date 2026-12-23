-- hit_g_bossymbolz04.lua
-- Runs when the object g_bossymbolz04 is hit; what it looks like is not known. Techniques such as Freeze, Power Down,
-- sleep and bind do nothing, a charged blow destroys it at once, and any other hit, also a fire, ice, thunder, dark
-- or poison technique, takes 50 HP: with 50 or more left it plays its small-hit sequence, with fewer than 50 left it
-- is destroyed.
be:MDLsetDMGTurn(0)
-- A technique of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens. Fire, ice,
-- thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
-- Not a charged blow (hit kind 20000), so an ordinary hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
-- The charged blow breaks it whatever HP it has left.
else
    be:MDLsetSeq("SQ_DDMG")
end
