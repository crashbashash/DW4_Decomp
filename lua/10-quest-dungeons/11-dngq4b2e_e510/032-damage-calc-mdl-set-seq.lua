-- hit_g_d2dktower.lua
-- Handles a hit on the g_d2dktower object: techniques do nothing, an ordinary hit takes 50 HP and plays a damage
-- reaction. Hits caught by the helper funcTameWazaHitCheck only play a reaction and take no HP.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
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
