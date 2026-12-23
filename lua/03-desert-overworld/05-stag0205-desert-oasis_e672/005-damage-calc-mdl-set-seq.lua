-- hit_g_eneplugz02.lua, hit_g_woodencasez02.lua
-- Runs when an energy plug or a wooden case is hit. Only techniques like Freeze, Power Down, sleep and bind (kinds
-- 40040 to 40099) do nothing to it. The charged blow breaks it at once (SQ_DDMG); any other hit, also by fire, ice,
-- thunder, dark or poison, takes 50 HP, and it breaks when fewer than 50 are left, otherwise it shows a small hit. In
-- this stage the 36th broken plug switches the energy generator on.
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
