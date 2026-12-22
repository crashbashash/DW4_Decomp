-- sinka10.lua
-- Unlocks digivolution entry 10 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 10)
mswk80077 = "TALKFONT02/font00/I<98>"
funcOneMessage(mswk80077)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
