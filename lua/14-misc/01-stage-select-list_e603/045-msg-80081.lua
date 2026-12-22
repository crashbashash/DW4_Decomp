-- sinka14.lua
-- Unlocks digivolution entry 14 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 14)
mswk80081 = "TALKFONT02/font00/I<102>"
funcOneMessage(mswk80081)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
