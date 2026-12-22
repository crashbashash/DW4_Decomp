-- bankshop.lua
-- Closes the talk window of the counter's Digi-Elf, waits until it is gone, lets players and enemies act again and
-- opens the bank window for the player who was talking.
be:DMsetSD("MODELCTRL", "i_talkwn", 0, "SQ_CLOSEL")
be:DMsetSD("MODELCTRL", "n_digilffic", 0, "SQ_CLOSEL")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT03/font00/CLR")
be:DMchkSD("MODELCTRL", "i_talkwn", 0, "ISRUN", "!=0")
be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
be:DMsetSD("MODELCTRL", "n_digilff", g_npcRamNo, "SQ_WAIT")
be:DMsetSD("SUBWND", nil, 0, "GENERATE", "BANK/I<" .. g_messPlayerNo .. ">")
be:DMrun()
