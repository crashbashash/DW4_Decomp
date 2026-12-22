-- saveshop.lua
-- Leaves the talk with n_digilfm for the save shop: closes the talk window, holds the players still, fades the
-- picture and goes to the stage stagIS12.
be:DMsetSD("MODELCTRL", "i_talkwn", 0, "SQ_CLOSEL")
be:DMsetSD("MODELCTRL", "n_digilfmic", 0, "SQ_CLOSEL")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT03/font00/CLR")
be:DMchkSD("MODELCTRL", "i_talkwn", 0, "ISRUN", "!=0")
be:DMsetSD("MODELCTRL", "n_digilfm", g_npcRamNo, "SQ_WAIT")
be:sd("PLAYER", nil, -1, "OFCTRL")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", 0)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagIS12", 90)
be:DMrun()
