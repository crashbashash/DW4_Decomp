-- n_digilfm_03.lua
-- Talk with the Digi-Elf (n_digilfm) number 3 of the developers' stage, who sends the players to another stage. The
-- first choice closes the talk, brings up the picture i_stback and opens the stage selection list (stchg01, the first
-- of nine pages); the second stays here and ends the talk. hit_n_digilfm starts it.
funcOpenMessage("talk", "n_digilfm", "デジルフ")
mswk80204 = "TALKFONT02/font00/I<81>"
funcOneMessage(mswk80204)
mswk80205 = "TALKFONT02/font01/I<82>"
mswk80206 = "TALKFONT02/font02/I<83>"
funcChoiceMessage(mswk80205, mswk80206)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
-- Closes the talk before the stage list opens. What the extra values 1 and "demo" do is decided in func.lua.
funcCloseMessage("talk", "n_digilfm", "デジルフ", 1, "demo")
be:DMsetSD("MODELCTRL", "i_stback", 0, "GENERATE", "SQ_OPEN")
-- Waits until i_stback is there, then opens the list.
be:DMchkSD("MODELCTRL", "i_stback", 0, "ISRUN", "==0")
be:DMsetLua("stchg01.lua")
be:DMcase(1)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
