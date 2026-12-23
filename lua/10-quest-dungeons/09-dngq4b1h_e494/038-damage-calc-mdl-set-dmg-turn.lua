-- hit_g_box.lua
-- When a player hits a box, the hit takes 100 HP from it and plays its breaking sequence. Fire, ice, thunder, dark
-- and poison techniques do this like any other blow; only techniques of the kinds 40040 to 40099 (Freeze, Power Down,
-- sleep, bind and the like) do nothing to it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
