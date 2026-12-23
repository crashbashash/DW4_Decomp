-- hit_g_b01cpole.lua
-- Runs when one of the five stone balls around Apocalymon is hit. Techniques like Freeze, Power Down, sleep and bind
-- do nothing; any other hit, also fire, ice, thunder, dark and poison techniques, takes 10 HP. A broken ball lets the
-- ring strike where its neighbours are gone too, and the last one starts the second half of the fight for him and his
-- companion f_bit.
be:MDLsetDMGTurn(0)
-- Only techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) do nothing to the ball.
-- Fire, ice, thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-10)
    -- Every hit takes a fixed 10 HP. With less than 10 left the ball breaks.
    if be:MDLgetHp() >= 10 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
        -- The ball's number is 0 to 4; plus 1, because Lua tables begin at 1.
        i = be:MDLgetRamNo() + 1
        -- rTbl: the neighbour on one side of each ball. rSet: which copy of the ring model g_b01dmgf1 belongs to the
        -- gap between the two.
        rTbl = {4, 0, 1, 2, 3}
        rSet = {1, 0, 4, 3, 2}
        -- That neighbour is gone too: the ring's copy for this gap plays its attack SQ_ATCK2. What the attack looks
        -- like is not shown here.
        if be:MDLisLive("g_b01cpole", rTbl[i]) == 0 then
            be:sd("MODELCTRL", "g_b01dmgf1", rSet[i], "SQ_ATCK2")
        end
        -- The same for the neighbour on the other side.
        lTbl = {1, 2, 3, 4, 0}
        lSet = {0, 4, 3, 2, 1}
        if be:MDLisLive("g_b01cpole", lTbl[i]) == 0 then
            be:sd("MODELCTRL", "g_b01dmgf1", lSet[i], "SQ_ATCK2")
        end
        -- Is any other ball still there? This one is left out, since it is only just breaking.
        all = 1
        for ramNo = 0, 4 do
            if be:MDLisLive("g_b01cpole", ramNo) == 1 and ramNo ~= be:MDLgetRamNo() then
                all = 0
            end
        end
        -- It was the last ball: all five copies of the ring get SQ_SWOF, the sequence for switching off.
        if all == 1 then
            for ramNo = 0, 4 do
                be:sd("MODELCTRL", "g_b01dmgf1", ramNo, "SQ_SWOF")
            end
            -- Apocalymon goes into his second half.
            be:sd("MODELCTRL", "f_apocaly", 0, "SQ_PHASE2")
            -- f_bit is his companion model. If it is not there it is made at his place, moved by 30 in height, and
            -- begins with SQ_PHASE2; otherwise it just plays that.
            if be:MDLisLive("f_bit", 0) == 0 then
                be:sd("MODELCTRL", "f_bit", 0, "GENERATE", "f_apocaly/I<0>/V<0,30,0>/V<0,90,0>/SQ_PHASE2")
            else
                be:sd("MODELCTRL", "f_bit", 0, "SQ_PHASE2")
            end
        end
    end
end
