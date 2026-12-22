-- hit_g_box.lua
-- When a player hits a box, any hit that is not a technique takes 100 HP from it and plays its breaking sequence;
-- techniques do nothing to it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
