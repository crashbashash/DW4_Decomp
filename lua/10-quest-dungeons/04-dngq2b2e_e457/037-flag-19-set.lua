-- chk_i_timenm0.lua
-- Called by the quest timer's waiting sequences to move the time on the screen one second down or up; it stops the
-- timer when all players have 0 HP. When a countdown runs out, it sets flag 19 (no script of this stage asks for it),
-- shows a message and takes the players to stagML11, where the exits and the game over of this stage lead too.
local local_0
local total = 0
-- Adds up the HP of everybody who plays; 0 means that all have fallen.
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
if total == 0 then
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
-- A quest with a time limit. Counter 0 holds the seconds left; g_counter_min and g_counter_sec are the same time as
-- shown.
elseif be:MDLisCallName("down") == 1 then
    if be:COUNTERget(0) > 0 then
        if g_counter_sec == 0 then
            g_counter_sec = 59
            g_counter_min = g_counter_min + -1
            be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
        else
            g_counter_sec = g_counter_sec + -1
        end
        be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
        local local_2 = be:COUNTERget(0) + -1
        be:COUNTERset(0, local_2)
        -- In the last minute each second has a sound, with a different one at every full ten seconds.
        if local_2 < 60 then
            if floor(local_2 / 10) * 10 == local_2 then
                be:sd("SOUND", nil, -1, "PLAY", "z3COUNT2")
            else
                be:sd("SOUND", nil, -1, "PLAY", "z3COUNT1")
            end
        end
    else
        -- Time is up: players and enemies stand still, and the scene that ends the quest begins.
        be:sd("PLAYER", nil, -1, "OFCTRL")
        be:sd("ENEMY", nil, -1, "OFCTRL")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "z3COUNT3")
        -- Set only here, when the time has run out. What it changes outside this stage is not known.
        be:FLGset(19, 1)
        be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_BLINK")
        -- Hides the players' displays and opens the message window.
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 60)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 60)
        be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN", 60)
        be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER", 60)
        g_talk = "mess"
        g_page = 0
        g_messPlayerNo = 0
        -- Waits until the window is there.
        be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
        funcOneMessage(mswk61008)
        be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
        -- Closes the picture, then goes to stagML11 at its usual entrance after one and a half seconds.
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01")
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 90)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 90)
        be:DMrun()
    end
-- A quest that measures the time taken: counter 0 holds the seconds so far and is no longer raised after about an
-- hour.
elseif be:MDLisCallName("up") == 1 and be:COUNTERget(0) <= 3601 then
    if g_counter_sec == 59 then
        g_counter_sec = 0
    else
        g_counter_sec = g_counter_sec + 1
    end
    if g_counter_sec == 0 then
        g_counter_min = g_counter_min + 1
        -- At 60 minutes the timer stops, and the display stays at 59:59.
        if g_counter_min == 60 then
            be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP", 10)
        else
            be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
            be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
        end
    else
        be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
    end
    local local_2 = be:COUNTERget(0) + 1
    be:COUNTERset(0, local_2)
end
