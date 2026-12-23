-- hit_g_gfblockz05.lua
-- Runs when one of the fortress blocks is hit. Only techniques such as Freeze, Power Down, sleep and bind (kinds
-- 40040 to 40099) do nothing; fire, ice, thunder, dark and poison ones hit like any other blow. An ordinary blow
-- takes 20 HP and the block breaks when fewer than 20 are left, while a hit that funcTameWazaHitCheck recognises
-- breaks it at once.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-20)
    if be:MDLgetHp() >= 20 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
