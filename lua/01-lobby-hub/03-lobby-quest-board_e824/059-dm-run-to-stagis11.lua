-- cardshop.lua
-- Leaves the lobby for the card shop, stage stagIS11: closes the talk window with the female Digi-Elf, stops the
-- players, darkens the picture and changes the stage.
be:DMsetSD("MODELCTRL", "i_talkwn", 0, "SQ_CLOSEL")
be:DMsetSD("MODELCTRL", "n_digilffic", 0, "SQ_CLOSEL")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT03/font00/CLR")
be:DMchkSD("MODELCTRL", "i_talkwn", 0, "ISRUN", "!=0")
be:DMsetSD("MODELCTRL", "n_digilff", g_npcRamNo, "SQ_WAIT")
be:sd("PLAYER", nil, -1, "OFCTRL")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", 0)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagIS11", 90)
be:DMrun()
