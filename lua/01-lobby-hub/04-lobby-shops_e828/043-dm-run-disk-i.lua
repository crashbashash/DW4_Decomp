-- diskshop.lua
-- Opens the disk shop for the player who was talking to the Digi-Elf: closes the talk window and her picture, lets
-- players and enemies act again, then brings up the shop's window.
be:DMsetSD("MODELCTRL", "i_talkwn", 0, "SQ_CLOSEL")
be:DMsetSD("MODELCTRL", "n_digilffic", 0, "SQ_CLOSEL")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT03/font00/CLR")
be:DMchkSD("MODELCTRL", "i_talkwn", 0, "ISRUN", "!=0")
be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
be:DMsetSD("MODELCTRL", "n_digilff", g_npcRamNo, "SQ_WAIT")
be:DMsetSD("SUBWND", nil, 0, "GENERATE", "DISK/I<" .. g_messPlayerNo .. ">")
be:DMrun()
