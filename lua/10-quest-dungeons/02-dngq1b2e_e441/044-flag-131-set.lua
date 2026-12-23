-- hit_g_dwbutton2.lua
-- Runs when one of the two g_dwbutton2 wall switches is hit: alone it goes off again after a short time, later for a
-- single player. With both on (flags 131 and 132), counter 0 of the timer drops by 20 seconds on the lowest
-- difficulty, else 15, unless Mammos is dead. This helps if the timer counts up; which way it runs here is not known.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
-- local_2: how many frames a switch hit alone stays on. One player gets 1.5 seconds to reach the other, a group only
-- a quarter of a second.
local local_2 = 0
if be:SYSgetPlayerNinzu() == 1 then
    local_2 = 90
else
    local_2 = 15
end
-- local_3: the seconds taken off the timer.
local local_3 = 0
if be:SYSgetDifficulty() == 0 then
    local_3 = 20
else
    local_3 = 15
end
-- local_4 becomes 1 when this hit makes both switches be on.
local local_4 = 0
if be:MDLgetRamNo() == 0 then
    -- Switch 0. Flag 131 means it is on already; then the hit does nothing.
    if be:FLGisOn(131) == 0 then
        be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
        be:MDLsetSeq("SQ_SWON")
        be:FLGset(131, 1)
        if be:FLGisOn(132) == 1 then
            local_4 = 1
            -- Both are on: the other switch goes to SQ_ONLOOP, the sequence start.lua uses for switches that stay on.
            be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
        else
            -- Hit alone: goes off after the delay. off_g_dwbutton2.lua then clears its flag, so it can be hit again.
            be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_SWOF", local_2)
        end
    end
-- Switch 1 with flag 132, in the same way.
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(132) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(132, 1)
    if be:FLGisOn(131) == 1 then
        local_4 = 1
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_ONLOOP")
    else
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_SWOF", local_2)
    end
end
-- Both on and Mammos not beaten (flag 115 off). Nothing here keeps counter 0 from falling below 0.
if local_4 == 1 and be:FLGisOn(115) ~= 1 then
    be:COUNTERset(0, be:COUNTERget(0) - local_3)
    -- Minutes and seconds for the two numbers on the screen, worked out anew.
    g_counter_min = floor(be:COUNTERget(0) / 60)
    g_counter_sec = be:COUNTERget(0) - 60 * g_counter_min
    be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
    be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
    -- The timer blinks for a second with a row of counting sounds, then runs on.
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_BLINK")
    local local_5
    for delay = 11, 60, 7 do
        be:sd("SOUND", nil, -1, "PLAY", "z3COUNT1", delay)
    end
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_WAIT", 60)
end
