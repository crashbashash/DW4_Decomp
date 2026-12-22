-- first.lua
-- Begins the stage: shows the quest's count (counter 3, set to 0 first if g_intro is 1) and brings the players in. At
-- entrance 0 this is a scene with cameras and a message; elsewhere they simply walk in.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
if g_intro == 1 then
    be:COUNTERset(3, 0)
end
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
be:sd("MODELCTRL", "i_questnm1", 0, "GENERATE", "V<-292,208,0>/SQ_OPEN", 180)
if be:PLAYERgetPos() == 0 then
    be:DMsetSD("SOUND", nil, -1, "BGMSTOP")
    be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "==1")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 20)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 65)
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
    funcOneMessage(mswk81091)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "startctrl")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_THEME")
    be:DMrun()
else
    be:sd("SOUND", nil, -1, "PLAY", "QS_THEME")
    be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
end
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
