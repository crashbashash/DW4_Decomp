-- hit_g_box.lua
-- Runs when a box is hit: techniques like Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do nothing. Any
-- other hit, also fire, ice, thunder, dark and poison techniques, takes 100 HP and plays the box's SQ_DDMG sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
