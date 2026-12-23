-- hit_g_d2dktower.lua
-- Runs when the dark tower (g_d2dktower) is hit. An ordinary hit takes 50 HP, a charged one destroys it at once; only
-- techniques like Freeze, Power Down, sleep or bind do nothing. While the tower stands, enemy groups 3, 16, 17 and 18
-- start again whenever they are beaten; its destruction sets flag 220 (in ded_g_d2dktower.lua), which ends that.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- With less than 50 HP left the tower already breaks, although its HP need not be 0.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    -- A charged hit: the breaking sequence is played directly, so no HP has to be taken.
    be:MDLsetSeq("SQ_DDMG")
end
