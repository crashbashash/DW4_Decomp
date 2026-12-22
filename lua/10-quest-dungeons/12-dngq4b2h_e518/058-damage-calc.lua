-- hit_g_d2bkstone.lua
-- Works out a hit on the breakable stone: techniques do nothing, a normal hit takes 20 HP, and a hit recognised by
-- the helper funcTameWazaHitCheck takes all its HP. Then plays the small-hit or the breaking sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-20)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
