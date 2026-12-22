-- weaponshop.lua
-- Opens the weapon shop for the player who was talking to the n_digilfm shopkeeper: a scene closes the talk window
-- and the speaker's picture and name, lets players and enemies act again, then brings up the shop window.
be:DMsetSD("MODELCTRL", "i_talkwn", 0, "SQ_CLOSEL")
be:DMsetSD("MODELCTRL", "n_digilfmic", 0, "SQ_CLOSEL")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT03/font00/CLR")
be:DMchkSD("MODELCTRL", "i_talkwn", 0, "ISRUN", "!=0")
be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
be:DMsetSD("MODELCTRL", "n_digilfm", g_npcRamNo, "SQ_WAIT")
be:DMsetSD("SUBWND", nil, 0, "GENERATE", "WPU/I<" .. g_messPlayerNo .. ">")
be:DMrun()
