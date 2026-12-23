-- first.lua
-- Opens the stage when it begins: entrance scene, music, the quest's clock and the counts of defeated enemies per
-- player and in total. At the quest's start (g_intro is 1) it also sets the time by difficulty, clears the counts and
-- sets flag 385 (the middle of the quest Undead Yard), which no script of this stage asks for.

-- Three speakers' names for talks. Nothing further down in this script uses them.
mswkNPC028 = "TALKFONT03/font00/I<9>"
mswkNPC029 = "TALKFONT03/font00/I<10>"
mswkNPC031 = "TALKFONT03/font00/I<11>"
local local_0
local count = 0
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
-- The players cannot use the Gate Disk in this quest stage.
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
-- First arrival, at the quest's start. g_intro is not set in this script; start.lua sets it.
if g_intro == 1 then
    be:FLGset(385, 1)
    -- Loads the start jingle but holds it; the two waits go on when the sound is ready.
    be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_START")
    be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "==1")
    be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
    -- The camera 'entry' shows the party walking in while the picture becomes light.
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 60)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 105)
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    -- Hides the players' displays and opens the message window for one page in the middle.
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    -- The jingle sounds together with the message of the quest's start. What the message says is not known here.
    be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_START")
    funcOneMessage(mswk61005)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    -- A second camera scene, 'startctrl', runs to its end; then the usual camera is back and the players stand ready.
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "startctrl")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
    -- Counter 0 is the quest's time in seconds: 30 minutes on normal, 40 on hard, 50 on very hard.
    if be:SYSgetDifficulty() == 0 then
        be:COUNTERset(0, 1800)
    elseif be:SYSgetDifficulty() == 1 then
        be:COUNTERset(0, 2400)
    else
        be:COUNTERset(0, 3000)
    end
    -- Splits the time into minutes and seconds for the clock on the screen, which counts down.
    g_counter_min = floor(be:COUNTERget(0) / 60)
    g_counter_sec = be:COUNTERget(0) - 60 * g_counter_min
    be:DMsetSD("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
    be:DMsetSD("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
    be:DMsetSD("MODELCTRL", "i_timenm0", 0, "GENERATE", "V<-290,217,0>/SQ_OPENDOWN", 10)
    -- Counters 3 to 6 hold the defeated enemies of players 1 to 4; the quest starts at zero.
    be:COUNTERset(3, 0)
    be:COUNTERset(4, 0)
    be:COUNTERset(5, 0)
    be:COUNTERset(6, 0)
    -- Places from left to right on the screen, one for the count of each player.
    local list = {"-260", "-110", "40", "190"}
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            be:DMsetSD("NUMBERCTRL", "questnm0", playerIndex, "SETVALUE", "I<" .. be:COUNTERget(playerIndex + 3) .. ">")
            be:DMsetSD("MODELCTRL", "i_questnm0", playerIndex, "GENERATE", "V<" .. list[playerIndex + 1] .. ",-160,0>/SQ_OPEN", 10)
            count = count + 1
        end
    end
    -- With more than one player the sum of all counts is shown too.
    if 1 < count then
        g_counter_total = be:COUNTERget(3) + be:COUNTERget(4) + be:COUNTERget(5) + be:COUNTERget(6)
        be:DMsetSD("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. g_counter_total .. ">")
        be:DMsetSD("MODELCTRL", "i_questnm1", 0, "GENERATE", "V<-290,182,0>/SQ_OPEN", 10)
    end
    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_THEME", 30)
    be:DMrun()
-- Entrance 0, the usual one, but not at the quest's start: same scene with another message; time and counts go on as
-- saved.
elseif be:PLAYERgetPos() == 0 then
    be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_THEME")
    be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "==1")
    be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 60)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 105)
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_THEME")
    -- The message for this arrival: 'Undead Yard / Defeat as many enemies as possible!'
    funcOneMessage(mswk61006)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "startctrl")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
    g_counter_min = floor(be:COUNTERget(0) / 60)
    g_counter_sec = be:COUNTERget(0) - 60 * g_counter_min
    be:DMsetSD("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
    be:DMsetSD("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
    be:DMsetSD("MODELCTRL", "i_timenm0", 0, "GENERATE", "V<-290,217,0>/SQ_OPENDOWN", 10)
    local list = {"-260", "-110", "40", "190"}
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            be:DMsetSD("NUMBERCTRL", "questnm0", playerIndex, "SETVALUE", "I<" .. be:COUNTERget(playerIndex + 3) .. ">")
            be:DMsetSD("MODELCTRL", "i_questnm0", playerIndex, "GENERATE", "V<" .. list[playerIndex + 1] .. ",-160,0>/SQ_OPEN", 10)
            count = count + 1
        end
    end
    if 1 < count then
        g_counter_total = be:COUNTERget(3) + be:COUNTERget(4) + be:COUNTERget(5) + be:COUNTERget(6)
        be:DMsetSD("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. g_counter_total .. ">")
        be:DMsetSD("MODELCTRL", "i_questnm1", 0, "GENERATE", "V<-290,182,0>/SQ_OPEN", 10)
    end
    be:DMrun()
-- Any other entrance: no camera scene and no message. The players walk in, and the counts and the clock appear after
-- one second.
else
    be:sd("SOUND", nil, -1, "PLAY", "QS_THEME")
    g_counter_min = floor(be:COUNTERget(0) / 60)
    g_counter_sec = be:COUNTERget(0) - 60 * g_counter_min
    be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
    be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
    local list = {"-260", "-110", "40", "190"}
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            be:sd("NUMBERCTRL", "questnm0", playerIndex, "SETVALUE", "I<" .. be:COUNTERget(playerIndex + 3) .. ">")
            be:sd("MODELCTRL", "i_questnm0", playerIndex, "GENERATE", "V<" .. list[playerIndex + 1] .. ",-160,0>/SQ_OPEN", 60)
            count = count + 1
        end
    end
    if 1 < count then
        g_counter_total = be:COUNTERget(3) + be:COUNTERget(4) + be:COUNTERget(5) + be:COUNTERget(6)
        be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. g_counter_total .. ">")
        be:sd("MODELCTRL", "i_questnm1", 0, "GENERATE", "V<-290,182,0>/SQ_OPEN", 60)
    end
    be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
    be:sd("MODELCTRL", "i_timenm0", 0, "GENERATE", "V<-290,217,0>/SQ_OPENDOWN", 60)
    -- Flag 144 on: the clock is stopped right after it appears. Who sets the flag is not known; its meaning is seen
    -- only from this use.
    if be:FLGisOn(144) == 1 then
        be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP", 61)
    end
end
-- Shows every part of the models' switches.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
