-- hit_g_numepodz01.lua
-- Runs when one of the Nume pods along the river is hit. Status techniques such as Freeze, Power Down, sleep or bind
-- do nothing to it, a charged blow destroys it at once, and any other hit, fire or ice techniques included, takes 50
-- HP and destroys it when fewer than 50 are left. The areas along the river switch these pods on and off.

-- The pod does not turn towards the one who hit it.
be:MDLsetDMGTurn(0)
-- A status technique (kinds 40040 to 40099: Freeze, Power Down, sleep, bind and the like): nothing happens. Fire,
-- ice, thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
-- Not a charged blow either, so an ordinary hit or a fire, ice, thunder, dark or poison technique.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
