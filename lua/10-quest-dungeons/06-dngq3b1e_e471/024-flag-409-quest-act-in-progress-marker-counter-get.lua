-- chk_i_timenm0.lua
-- Called by the on-screen timer's own sequences for each second: takes one second off the quest clock (counter 0) or
-- adds one, and stops the timer when all players have 0 HP. When a countdown runs out, the quest Forbidden Shrine is
-- lost: its flags and the offering are cleared, the game-over scene plays and the players go to stagML11.
local local_0
-- Adds up the HP of all players; 0 means that everybody has fallen, and the clock stops.
local total = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
if total == 0 then
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
-- Countdown. Counter 0 holds all the seconds left; g_counter_min and g_counter_sec are only what the display shows.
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
        -- The sound qsGHOST plays whenever the seconds left are a multiple of 32 or of 24. Why these two numbers is
        -- not known.
        if floor(local_2 / 32) * 32 == local_2 then
            be:sd("SOUND", nil, -1, "PLAY", "qsGHOST")
        elseif floor(local_2 / 24) * 24 == local_2 then
            be:sd("SOUND", nil, -1, "PLAY", "qsGHOST")
        end
        -- Every tenth second has a different tick from the others.
        if floor(local_2 / 10) * 10 == local_2 then
            be:sd("SOUND", nil, -1, "PLAY", "z3COUNT2")
        else
            be:sd("SOUND", nil, -1, "PLAY", "z3COUNT1")
        end
    else
        -- Time is up. Flag 378 is the quest under way (Forbidden Shrine); 409, 571 and 424 mark parts of quests in
        -- progress. A player's fatal hit clears the same flags.
        be:FLGset(409, 0)
        be:FLGset(378, 0)
        be:FLGset(571, 0)
        be:FLGset(424, 0)
        -- Key item 11 is the offering: the party loses it.
        be:SYSctlFlagFolder("CLR", 11)
        be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_BLINK")
        be:sd("PLAYER", nil, -1, "OFCTRL")
        be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "z3COUNT3")
        -- Only player 1's Digimon plays its death; then the players' displays are hidden and the game-over picture
        -- comes.
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(0), 0, "SQ_DEAD", 60)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 60)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 60)
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_GAMEOVER", 110)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        -- The hurry music fades out in 30 frames, and the music QS_DONOT is loaded paused until the message window is
        -- there.
        be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "QS_HURRY/F<1.0>/F<0.0>/F<30>")
        be:DMsetSD("SOUND", nil, -1, "BGMSTOP", "QS_HURRY", 31)
        be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_DONOT", 32)
        be:DMchkSD("SOUND", nil, -1, "ISREADY", "QS_DONOT", "!=1")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_GAMEOVER", "!=0")
        be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
        be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
        -- Settings for funcOneMessage: a window without a speaker, and player 1 presses the button.
        g_talk = "mess"
        g_page = 0
        g_messPlayerNo = 0
        be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
        be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_DONOT")
        funcOneMessage(mswk61061)
        be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
        be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
        -- After the message the party goes to stagML11, through its usual entrance.
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 1)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 1)
        be:DMrun()
    end
-- Counting up, for a timer that shows the time used; no use of it in this stage is known. The limit is one hour and a
-- second.
elseif be:MDLisCallName("up") == 1 and be:COUNTERget(0) <= 3601 then
    if g_counter_sec == 59 then
        g_counter_sec = 0
    else
        g_counter_sec = g_counter_sec + 1
    end
    if g_counter_sec == 0 then
        g_counter_min = g_counter_min + 1
        -- At 60 minutes the timer stops and the display is not changed any more.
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
