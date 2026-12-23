-- hit_g_box.lua
-- Works out a hit on a box: techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do nothing.
-- Any other hit, also a fire, ice, thunder, dark or poison technique, takes 100 HP and plays the box's damage
-- sequence SQ_DDMG.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
