-- first.lua
-- Runs when the stage begins, starts the sounds and brings the players in. The first time it plays the quest's
-- opening scene with a message; once flag 121 is on, it plays the hurry music and shows the countdown timer instead.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
if g_intro == 1 then
    be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_START")
    be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "==1")
    be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 60)
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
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
    be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_START")
    funcOneMessage(mswk61016)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "startctrl")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_THEME", 30)
    be:DMrun()
elseif be:FLGisOn(121) ~= 1 then
    be:sd("SOUND", nil, -1, "PLAY", "QS_THEME")
    be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
else
    be:sd("SOUND", nil, -1, "PLAY", "QS_HURRY")
    g_counter_min = floor(be:COUNTERget(0) / 60)
    g_counter_sec = be:COUNTERget(0) - 60 * g_counter_min
    be:sd("NUMBERCTRL", "timenm0", 0, "SETVALUE", "I<" .. g_counter_min .. ">")
    be:sd("NUMBERCTRL", "timenm1", 0, "SETVALUE", "I<" .. g_counter_sec .. ">")
    be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
    be:sd("MODELCTRL", "i_timenm0", 0, "GENERATE", "V<-290,217,0>/SQ_OPENDOWN", 60)
end
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
