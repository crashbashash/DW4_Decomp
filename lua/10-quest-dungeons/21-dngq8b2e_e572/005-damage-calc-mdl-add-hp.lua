-- hit_g_d4bkwall.lua
-- Works out the damage when a breakable wall is hit: techniques take nothing here, an ordinary hit takes 34 HP, and a
-- hit that funcTameWazaHitCheck recognises takes all that is left. Then plays the small-hit or the destruction
-- sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
