-- chk_i_timenm0.lua
-- Moves the timer on the screen by one second, up or down as the word from its model's sequence says, and keeps the
-- time in seconds in counter 0. Counting up ends one second short of an hour; counting down simply does nothing more
-- at 0. The timer also stops when all players have 0 HP. Which way it runs in this stage is not known.
local local_0
-- Adds up the HP of all who play. 0 means nobody is left standing, so the timer is stopped.
local total = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
if total == 0 then
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
-- One second less. At 0 nothing happens any more: no stop and no penalty here.
elseif be:MDLisCallName("down") == 1 then
    if be:COUNTERget(0) ~= 0 then
        -- g_counter_min and g_counter_sec are counter 0 split into minutes and seconds, for the two numbers on the
        -- screen.
        if g_counter_sec == 0 then
            g_counter_sec = 59
        else
            g_counter_sec = g_counter_sec + -1
        end
        if g_counter_sec == 59 then
            g_counter_min = g_counter_min + -1
            -- minNum is not set here, and a variable never set is not -1, so this branch is not taken. Probably meant
            -- for g_counter_min, to stop below zero minutes.
            if minNum == -1 then
                be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
                be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP", 10)
            else
                -- timenm1 shows the seconds, timenm0 the minutes.
                be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
                be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
            end
        else
            be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
        end
        local local_2 = be:COUNTERget(0) + -1
        be:COUNTERset(0, local_2)
    end
elseif be:MDLisCallName("up") == 1 then
    -- One second more, up to 3599, which is 59 minutes and 59 seconds. After that the timer stops.
    if be:COUNTERget(0) < 3600 + -1 then
        local local_2 = be:COUNTERget(0) + 1
        be:COUNTERset(0, local_2)
        -- Here minutes and seconds are worked out anew from counter 0.
        g_counter_min = floor(be:COUNTERget(0) / 60)
        g_counter_sec = be:COUNTERget(0) - 60 * g_counter_min
        be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
        be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
    else
        be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
    end
end
