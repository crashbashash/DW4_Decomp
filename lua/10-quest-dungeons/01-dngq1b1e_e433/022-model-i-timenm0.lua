-- chk_i_timenm0.lua
-- Moves the quest timer on the screen by one second, up or down as the timer model's waiting sequences call for, and
-- keeps the time in counter 0. Counting up ends one second short of an hour, counting down at 0; the timer also stops
-- when all players have 0 HP.
local local_0
local total = 0
-- Adds up the HP of everybody who plays; 0 means that the whole party is down.
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
-- The time does not run on while nobody is standing. What starts it again afterwards is not shown here.
if total == 0 then
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
-- Counting down. This quest begins at 0, where this part does nothing. g_counter_min and g_counter_sec are the time
-- on the screen, counter 0 the same in seconds.
elseif be:MDLisCallName("down") == 1 then
    if be:COUNTERget(0) ~= 0 then
        if g_counter_sec == 0 then
            g_counter_sec = 59
        else
            g_counter_sec = g_counter_sec + -1
        end
        -- The seconds have just gone from 0 to 59: a minute less.
        if g_counter_sec == 59 then
            g_counter_min = g_counter_min + -1
            -- minNum is given no value here, so this branch does not run. Probably g_counter_min was meant, but that
            -- is not certain.
            if minNum == -1 then
                be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
                be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP", 10)
            else
                be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
                be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
            end
        else
            be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
        end
        local local_2 = be:COUNTERget(0) + -1
        be:COUNTERset(0, local_2)
    end
-- Counting up, as the quest time does from 0.
elseif be:MDLisCallName("up") == 1 then
    -- The highest time is 3599 seconds, 59:59; then the timer stops.
    if be:COUNTERget(0) < 3600 + -1 then
        local local_2 = be:COUNTERget(0) + 1
        be:COUNTERset(0, local_2)
        -- Works out minutes and seconds anew from counter 0, for the two numbers on the screen.
        g_counter_min = floor(be:COUNTERget(0) / 60)
        g_counter_sec = be:COUNTERget(0) - 60 * g_counter_min
        be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
        be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
    else
        be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
    end
end
