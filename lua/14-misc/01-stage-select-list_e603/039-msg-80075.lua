-- sinka08.lua
-- Unlocks digivolution entry 8 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 8)
mswk80075 = "TALKFONT02/font00/I<96>"
funcOneMessage(mswk80075)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
