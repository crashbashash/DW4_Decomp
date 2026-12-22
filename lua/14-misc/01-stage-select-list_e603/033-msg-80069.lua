-- sinka02.lua
-- Unlocks digivolution entry 2 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 2)
mswk80069 = "TALKFONT02/font00/I<90>"
funcOneMessage(mswk80069)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
