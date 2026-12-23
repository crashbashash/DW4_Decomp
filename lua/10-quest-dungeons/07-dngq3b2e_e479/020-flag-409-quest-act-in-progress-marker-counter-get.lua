-- chk_i_timenm0.lua
-- Called again and again by the on-screen quest timer (model i_timenm0) while it runs: moves it by one second, down
-- or up, and stops it when all players have 0 HP. When a countdown runs out, the quest has failed: it clears flag 378
-- (quest under way: Forbidden Shrine) and other quest markers, plays the game-over scene and sends the players to
-- stagML11.
local local_0
local total = 0
-- Adds up the HP of everybody who plays; 0 means that all have fallen, and the clock stops.
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
if total == 0 then
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
-- The timer's sequence says with the word 'down' or 'up' which way it counts.
elseif be:MDLisCallName("down") == 1 then
    -- Counter 0 is the quest's clock in seconds, and is saved; g_counter_min and g_counter_sec are only the digits on
    -- the screen.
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
        -- An extra sound, qsGHOST, whenever the seconds left are a multiple of 32 or of 24.
        if floor(local_2 / 32) * 32 == local_2 then
            be:sd("SOUND", nil, -1, "PLAY", "qsGHOST")
        elseif floor(local_2 / 24) * 24 == local_2 then
            be:sd("SOUND", nil, -1, "PLAY", "qsGHOST")
        end
        -- The tick of each second; every tenth one sounds different.
        if floor(local_2 / 10) * 10 == local_2 then
            be:sd("SOUND", nil, -1, "PLAY", "z3COUNT2")
        else
            be:sd("SOUND", nil, -1, "PLAY", "z3COUNT1")
        end
    else
        -- Time is up. Flags 409, 571 and 424 mark a quest in progress, 378 is the Forbidden Shrine; no more is known
        -- of the first three here.
        be:FLGset(409, 0)
        be:FLGset(378, 0)
        be:FLGset(571, 0)
        be:FLGset(424, 0)
        -- Takes key item 11, the offering, from the party.
        be:SYSctlFlagFolder("CLR", 11)
        -- The scene: the timer blinks, everybody stands still, player 1's Digimon falls and the players' displays are
        -- hidden.
        be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_BLINK")
        be:sd("PLAYER", nil, -1, "OFCTRL")
        be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "z3COUNT3")
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(0), 0, "SQ_DEAD", 60)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 60)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 60)
        -- The game-over picture covers the screen; the music QS_HURRY fades out and QS_DONOT is made ready.
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_GAMEOVER", 110)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "QS_HURRY/F<1.0>/F<0.0>/F<30>")
        be:DMsetSD("SOUND", nil, -1, "BGMSTOP", "QS_HURRY", 31)
        be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_DONOT", 32)
        be:DMchkSD("SOUND", nil, -1, "ISREADY", "QS_DONOT", "!=1")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_GAMEOVER", "!=0")
        -- A message window without a speaker, with centred text; it waits for a button.
        be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
        be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
        g_talk = "mess"
        g_page = 0
        g_messPlayerNo = 0
        be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
        be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_DONOT")
        funcOneMessage(mswk61061)
        be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
        be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
        -- Leaves for stagML11, by its usual entrance.
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 1)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 1)
        be:DMrun()
    end
-- Counting up, for at most about an hour (3601 seconds). What a quest uses it for is not shown in this stage.
elseif be:MDLisCallName("up") == 1 and be:COUNTERget(0) <= 3601 then
    if g_counter_sec == 59 then
        g_counter_sec = 0
    else
        g_counter_sec = g_counter_sec + 1
    end
    if g_counter_sec == 0 then
        g_counter_min = g_counter_min + 1
        -- At 60 minutes the clock stops, and the display stays at 59:59.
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
