-- chk_i_timenm0.lua
-- Moves the quest's clock on the screen by one second, down or up, each time the clock's waiting sequence calls it,
-- and stops the clock when all players have 0 HP. When a countdown runs out, it shows a message and takes the party
-- to the Main Lobby (stagML11). It then also sets flag 19; no script of this stage asks for it.
local local_0
-- Adds up the HP of all who play; 0 means that everybody is down, and the clock stops.
local total = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
if total == 0 then
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
-- Countdown. Counter 0 holds the seconds left; g_counter_min and g_counter_sec are the same time as shown on the
-- screen.
elseif be:MDLisCallName("down") == 1 then
    if be:COUNTERget(0) > 0 then
        if g_counter_sec == 0 then
            g_counter_sec = 59
            g_counter_min = g_counter_min + -1
            -- timenm0 shows the minutes, timenm1 the seconds.
            be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
        else
            g_counter_sec = g_counter_sec + -1
        end
        be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
        local local_2 = be:COUNTERget(0) + -1
        be:COUNTERset(0, local_2)
        -- In the last minute every second is heard, with another sound at each full ten seconds.
        if local_2 < 60 then
            if floor(local_2 / 10) * 10 == local_2 then
                be:sd("SOUND", nil, -1, "PLAY", "z3COUNT2")
            else
                be:sd("SOUND", nil, -1, "PLAY", "z3COUNT1")
            end
        end
    -- Time is up: players and enemies stand still, and the clock blinks.
    else
        be:sd("PLAYER", nil, -1, "OFCTRL")
        be:sd("ENEMY", nil, -1, "OFCTRL")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "z3COUNT3")
        -- What flag 19 changes later is not known.
        be:FLGset(19, 1)
        be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_BLINK")
        -- After a second the players' displays are hidden and a message window opens.
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 60)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 60)
        be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN", 60)
        be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER", 60)
        -- Prepares the window for funcOneMessage: a plain message, first page, player 1.
        g_talk = "mess"
        g_page = 0
        g_messPlayerNo = 0
        be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
        -- The text's variable is not set in this file but in start.lua; it says: The time is up! Return to the lobby.
        funcOneMessage(mswk61008)
        be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
        -- The picture closes and the party goes to the Main Lobby, by its usual entrance.
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01")
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 90)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 90)
        be:DMrun()
    end
-- Counting up: counter 0 holds the seconds passed. The limit is just over an hour.
elseif be:MDLisCallName("up") == 1 and be:COUNTERget(0) <= 3601 then
    if g_counter_sec == 59 then
        g_counter_sec = 0
    else
        g_counter_sec = g_counter_sec + 1
    end
    if g_counter_sec == 0 then
        g_counter_min = g_counter_min + 1
        -- At 60 minutes the clock stops; the numbers on the screen are not changed any more.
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
