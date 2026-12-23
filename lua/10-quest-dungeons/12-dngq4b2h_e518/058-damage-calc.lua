-- hit_g_d2bkstone.lua
-- Runs when the breakable stone is hit: techniques like Freeze, Power Down, sleep or bind (kinds 40040 to 40099) do
-- nothing. Any other blow, also a fire or ice technique, takes 20 HP, a charged one all its HP at once. Then plays
-- the small wound or, with no HP left, the breaking sequence; ded_g_d2bkstone.lua records the destruction.

-- The stone does not turn towards the player who hit it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks whether it was a charged blow.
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
