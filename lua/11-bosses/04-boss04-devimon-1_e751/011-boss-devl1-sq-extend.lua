-- p2w_f_devl1c.lua
-- Called by the sequence SQ_ENTR of f_devl1c, the model that cal_f_devl1.lua makes appear above one of four places in
-- the arena. If no e_mecha4bs is counted as living, Devimon is at the arena's edge and has not been beaten down, he
-- warps in; otherwise the living e_mecha4bs without a damage mark play SQ_EXTEND. What that shows is not known.

-- One mark for each of the three e_mecha4bs, set to 0 here only if it has no value yet. A marked copy is left out
-- below. Who sets them to 1 is not shown here.
if not g_DmgChk0 then
    g_DmgChk0 = 0
end
if not g_DmgChk1 then
    g_DmgChk1 = 0
end
if not g_DmgChk2 then
    g_DmgChk2 = 0
end
-- None of the four places is chosen any more; aim_e_mecha4bs.lua then sets no target.
g_UFOPos = -1
-- g_act 1: Devimon is at the edge of the arena. g_devlDmgChk 0: he has not been beaten down.
if g_mecha4live < 1 and g_act == 1 and g_devlDmgChk == 0 then
    be:sd("MODELCTRL", "f_devl1", 0, "SQ_SWARPIN")
else
    local local_0
    local local_1 = 0
    for ramNo = 0, 2 do
        -- local_1 becomes 1 when this copy has its mark; it is then left alone.
        local_1 = 0
        if ramNo == 0 and g_DmgChk0 == 1 then
            local_1 = 1
        elseif ramNo == 1 and g_DmgChk1 == 1 then
            local_1 = 1
        elseif ramNo == 2 and g_DmgChk2 == 1 then
            local_1 = 1
        end
        if be:MDLisLive("e_mecha4bs", ramNo) == 1 and local_1 == 0 then
            be:sd("MODELCTRL", "e_mecha4bs", ramNo, "SQ_EXTEND", 0)
        end
    end
end
