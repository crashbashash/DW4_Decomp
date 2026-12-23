-- hit_g_d2dktower.lua
-- When the dark tower is hit: techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do
-- nothing, a charged blow with the weapon destroys it at once, and any other hit, also by fire or ice techniques,
-- takes 50 HP. It breaks as soon as less than 50 HP is left. Its destruction (ded_g_d2dktower.lua) sets flag 127,
-- after which enemy groups 7, 12, 13 and 14 no longer restart when finished.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
-- 0: not a charged blow, so an ordinary hit that only wears the tower down.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- SQ_DDMG is the sequence in which the tower breaks up and vanishes.
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
