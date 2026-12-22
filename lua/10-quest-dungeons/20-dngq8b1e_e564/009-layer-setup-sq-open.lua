-- first.lua
-- Runs when the stage begins: sets the players' status and brings them in. At entrance 0 a scene with its own camera
-- and a message is played before the quest music starts; at any other entrance the players just walk in to the music.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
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
    funcOneMessage(mswk61093)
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
else
    be:sd("SOUND", nil, -1, "PLAY", "QS_THEME")
    be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
end
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
