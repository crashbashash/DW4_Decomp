-- sinka07.lua
-- Unlocks digivolution entry 7 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 7)
mswk80074 = "TALKFONT02/font00/I<95>"
funcOneMessage(mswk80074)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
