-- first.lua
-- Runs when the stage begins, starts the sounds and brings the players in. With g_intro at 1 it plays the quest's
-- opening scene with a message. Otherwise the players just walk in; once flag 121 is on (the way back against the
-- clock, set outside this stage), the hurry music plays and the countdown timer appears.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
-- The players cannot use the Gate Disk here.
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
-- g_intro is a global of this visit, set by the stage's start script (start.lua): 1 asks for the opening scene.
if g_intro == 1 then
    -- Gets the opening music ready but paused, and waits until the sound is loaded.
    be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_START")
    be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "==1")
    be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
    -- The entry camera runs while the picture gets light and the players walk in.
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 60)
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    -- Hides the players' displays and opens the message window.
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    -- Globals for the message window: its kind, page and player.
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    -- The opening music sounds, and one page is shown until a button is pressed.
    be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_START")
    funcOneMessage(mswk61016)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    -- A second camera movement, then the usual camera; the players can act and the quest's music begins.
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "startctrl")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_THEME", 30)
    be:DMrun()
-- No opening scene and not yet on the way back: music, light, and the players walk in.
elseif be:FLGisOn(121) ~= 1 then
    be:sd("SOUND", nil, -1, "PLAY", "QS_THEME")
    be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
else
    be:sd("SOUND", nil, -1, "PLAY", "QS_HURRY")
    -- Counter 0 is the quest clock in seconds. It is saved, so the time goes on from stage to stage; here it is split
    -- into minutes and seconds.
    g_counter_min = floor(be:COUNTERget(0) / 60)
    g_counter_sec = be:COUNTERget(0) - 60 * g_counter_min
    be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
    be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
    be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
    -- The timer appears after one second. Its own sequences call chk_i_timenm0.lua, which counts the clock.
    be:sd("MODELCTRL", "i_timenm0", 0, "GENERATE", "V<-290,217,0>/SQ_OPENDOWN", 60)
end
-- ALLON shows every prepared part of the stage's picture; it takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
