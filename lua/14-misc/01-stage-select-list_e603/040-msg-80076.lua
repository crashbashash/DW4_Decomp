-- sinka09.lua
-- Unlocks digivolution entry 9 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 9)
mswk80076 = "TALKFONT02/font00/I<97>"
funcOneMessage(mswk80076)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
