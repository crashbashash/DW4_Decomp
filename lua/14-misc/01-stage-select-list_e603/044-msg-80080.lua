-- sinka13.lua
-- Unlocks digivolution entry 13 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 13)
mswk80080 = "TALKFONT02/font00/I<101>"
funcOneMessage(mswk80080)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
