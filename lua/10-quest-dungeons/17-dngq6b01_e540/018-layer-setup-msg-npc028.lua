-- first.lua
-- Runs when the stage begins: sets three speakers' names, starts the dungeon's background sound and plays the opening
-- scene, in which the players walk in and a message is shown. Then the usual camera, displays and music take over.
mswkNPC028 = "TALKFONT03/font00/I<9>"
mswkNPC030 = "TALKFONT03/font00/I<10>"
mswkNPC031 = "TALKFONT03/font00/I<11>"
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
be:sd("MODELCTRL", "g_000bcaps", -1, "SQ_ERAS")
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_START")
be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "==1")
be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry", 60)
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
funcOneMessage(mswk61076)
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
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
