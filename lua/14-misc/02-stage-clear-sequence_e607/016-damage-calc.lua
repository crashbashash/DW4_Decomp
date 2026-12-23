-- hit_g_bush01z01.lua
-- Runs when a bush is hit. An ordinary hit takes 50 HP and plays a small hit or, with less than 50 HP left, the
-- destruction; a charged blow destroys it at once. Fire, ice, thunder, dark and poison techniques count as ordinary
-- hits; only techniques such as Freeze, Power Down, sleep and bind do nothing to it.
be:MDLsetDMGTurn(0)
-- True only for kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens. Fire, ice,
-- thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
-- funcTameWazaHitCheck asks for the charged blow (kind 20000). 0: it was another hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- SQ_DDMG is the end of the bush: it breaks up and vanishes.
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
