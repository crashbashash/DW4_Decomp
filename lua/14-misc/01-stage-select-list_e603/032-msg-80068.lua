-- sinka01.lua
-- Unlocks digivolution entry 1 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 1)
mswk80068 = "TALKFONT02/font00/I<89>"
funcOneMessage(mswk80068)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
