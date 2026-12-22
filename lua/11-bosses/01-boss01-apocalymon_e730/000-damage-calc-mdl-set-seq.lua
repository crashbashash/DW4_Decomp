-- hit_f_bit.lua
-- Runs when Apocalymon's companion model f_bit is hit: every hit takes a fixed 50 HP. With at least 50 HP left it
-- plays the small-hit sequence, otherwise SQ_DDMG.
be:MDLaddHp(-50)
if be:MDLgetHp() >= 50 then
    be:MDLsetSeq("SQ_SDMG")
else
    be:MDLsetSeq("SQ_DDMG")
end
