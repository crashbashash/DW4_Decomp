-- hit_g_factgatez06.lua
-- Runs when the factory gate on the river is hit. A charged blow plays its death sequence at once, a technique that
-- funcTechWazaHitCheck recognises does nothing, and any other hit takes 50 HP. When fewer than 50 HP are left, the
-- gate and its two eyes play their death sequence and the camera shakes.
be:MDLsetDMGTurn(0)
-- Techniques of the kinds 40040 to 40099 do nothing to the gate.
if funcTechWazaHitCheck() == 1 then
-- 0 means that it was not a charged blow (kind 20000).
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
        -- The two factory eyes, copies 0 and 1, flinch together with the gate.
        be:sd("MODELCTRL", "g_facteyez06", 0, "SQ_SDMG")
        be:sd("MODELCTRL", "g_facteyez06", 1, "SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DEAD01")
        be:sd("MODELCTRL", "g_facteyez06", 0, "SQ_DEAD01")
        be:sd("MODELCTRL", "g_facteyez06", 1, "SQ_DEAD01")
        be:sd("CAMERA", nil, -1, "SHAKE", "15/F<0.2>/F<3.0>/F<60.0>,10")
        -- Script variable for this visit, also used by brk_r_boatz01.lua, which destroys gate and eyes when the
        -- boat's break sequence calls it.
        g_IFLG10 = 1
    end
else
    -- Charged blow: the gate dies whatever its HP. The eyes, the shaking and g_IFLG10 are left out here.
    be:MDLsetSeq("SQ_DEAD01")
end
