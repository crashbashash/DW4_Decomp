-- sinka15.lua
-- Unlocks digivolution entry 15 for the player who is talking to the Digi-Elf, then shows a message (the same text as
-- for entry 0) and closes the talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 15)
mswk80082 = "TALKFONT02/font00/I<88>"
funcOneMessage(mswk80082)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
