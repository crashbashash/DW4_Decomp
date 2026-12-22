-- connoisseur.lua
-- Opens the connoisseur's service window (CNOS) for the player who was talking, after closing the talk window with
-- the n_digilfm person and letting players and enemies act again.
be:DMsetSD("MODELCTRL", "i_talkwn", 0, "SQ_CLOSEL")
be:DMsetSD("MODELCTRL", "n_digilfmic", 0, "SQ_CLOSEL")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT03/font00/CLR")
be:DMchkSD("MODELCTRL", "i_talkwn", 0, "ISRUN", "!=0")
be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
be:DMsetSD("MODELCTRL", "n_digilfm", g_npcRamNo, "SQ_WAIT")
be:DMsetSD("SUBWND", nil, 0, "GENERATE", "CNOS/I<" .. g_messPlayerNo .. ">")
be:DMrun()
